#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <tf2/exceptions.hpp>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Transform.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

#include <mujoco/mujoco.h>
#include <GLFW/glfw3.h>

using namespace std::chrono_literals;

// --- One Euro Filter Structure ---
struct OneEuroFilter {
    double freq;
    double min_cutoff;
    double beta;
    double d_cutoff;
    double x_prev;
    double dx_prev;
    bool first = true;

    OneEuroFilter(double f = 100.0, double mc = 1.0, double b = 0.01, double dc = 1.0)
        : freq(f), min_cutoff(mc), beta(b), d_cutoff(dc), x_prev(0.0), dx_prev(0.0) {}

    double filter(double x) {
        if (first) {
            x_prev = x;
            first = false;
            return x;
        }
        double dx = (x - x_prev) * freq;
        double alpha_d = get_alpha(d_cutoff);
        double edx = alpha_d * dx + (1.0 - alpha_d) * dx_prev;
        dx_prev = edx;

        double cutoff = min_cutoff + beta * std::abs(edx);
        double alpha = get_alpha(cutoff);
        double result = alpha * x + (1.0 - alpha) * x_prev;
        x_prev = result;
        return result;
    }

    double get_alpha(double cutoff) {
        double tau = 1.0 / (2.0 * M_PI * cutoff);
        return 1.0 / (1.0 + tau * freq);
    }

    void reset() { first = true; }
};

class ViveMujocoViewer : public rclcpp::Node
{
public:
  ViveMujocoViewer(
    const std::string& model_path,
    const std::string& target_frame,
    const std::string& source_frame)
  : Node("vive_mujoco_viewer"),
    target_frame_(target_frame),
    source_frame_(source_frame)
  {
    tf_buffer_ = std::make_unique<tf2_ros::Buffer>(this->get_clock());

    char error[1000] = "Could not load model";
    model_ = mj_loadXML(model_path.c_str(), nullptr, error, sizeof(error));
    if (!model_) {
      RCLCPP_FATAL(this->get_logger(), "mj_loadXML failed: %s", error);
      throw std::runtime_error("Failed to load MuJoCo XML");
    }

    data_ = mj_makeData(model_);
    body_id_ = mj_name2id(model_, mjOBJ_BODY, "vive_tracker");
    if (body_id_ < 0 || (mocap_id_ = model_->body_mocapid[body_id_]) < 0) {
      throw std::runtime_error("'vive_tracker' body or mocap not found");
    }

    // 필터 초기화 (기본 주파수 100Hz 가정)
    // 위치용 필터 (정밀도를 위해 beta를 낮게 설정)
    for(int i=0; i<3; ++i) pos_filters_.emplace_back(100.0, 1.0, 0.01, 1.0);
    // 회전용 필터 (쿼터니언 성분별 적용)
    for(int i=0; i<4; ++i) quat_filters_.emplace_back(100.0, 1.0, 0.01, 1.0);

    init_glfw();
    init_mujoco_visualization();
    mj_forward(model_, data_);
  }

  // (소멸자, init_glfw, init_mujoco_visualization, handle_keyboard 등은 이전과 동일)
  ~ViveMujocoViewer() {
    mjv_freeScene(&scene_); mjr_freeContext(&context_);
    if (window_) { glfwDestroyWindow(window_); glfwTerminate(); }
    if (data_) mj_deleteData(data_); if (model_) mj_deleteModel(model_);
  }

  void run() {
    tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);
    while (rclcpp::ok() && !glfwWindowShouldClose(window_)) {
      glfwPollEvents();
      handle_keyboard();
      rclcpp::spin_some(shared_from_this());
      update_tracker_from_tf();
      render_once();
      std::this_thread::sleep_for(10ms); // 약 100Hz 루프
    }
  }

private:
  void update_tracker_from_tf() {
    geometry_msgs::msg::TransformStamped t;
    try {
      // 50ms 과거 데이터를 가져와 TF 보간(Interpolation) 유도
      t = tf_buffer_->lookupTransform(target_frame_, source_frame_, 
                                     this->get_clock()->now() - rclcpp::Duration(0, 50000000));

      tf2::Transform current_tf;
      tf2::fromMsg(t.transform, current_tf);

      if (reset_requested_) {
        initialized_ = false;
        reset_requested_ = false;
        for(auto& f : pos_filters_) f.reset();
        for(auto& f : quat_filters_) f.reset();
      }

      if (!initialized_) {
        initial_tf_inv_ = current_tf.inverse();
        initialized_ = true;
        RCLCPP_INFO(this->get_logger(), "Pose Recalibrated.");
      }

      tf2::Transform calibrated_tf = initial_tf_inv_ * current_tf;
      tf2::Vector3 pos = calibrated_tf.getOrigin();
      tf2::Quaternion q = calibrated_tf.getRotation();

      // --- One Euro Filter 적용 ---
      data_->mocap_pos[3 * mocap_id_ + 0] = pos_filters_[0].filter(pos.x());
      data_->mocap_pos[3 * mocap_id_ + 1] = pos_filters_[1].filter(pos.y());
      data_->mocap_pos[3 * mocap_id_ + 2] = pos_filters_[2].filter(pos.z());

      data_->mocap_quat[4 * mocap_id_ + 0] = quat_filters_[0].filter(q.w());
      data_->mocap_quat[4 * mocap_id_ + 1] = quat_filters_[1].filter(q.x());
      data_->mocap_quat[4 * mocap_id_ + 2] = quat_filters_[2].filter(q.y());
      data_->mocap_quat[4 * mocap_id_ + 3] = quat_filters_[3].filter(q.z());
      
      // 쿼터니언 정규화 (필터링 후 데이터 왜곡 방지)
      mju_normalize4(&data_->mocap_quat[4 * mocap_id_]);

    } catch (const tf2::TransformException& ex) {
      RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 2000, "TF Error: %s", ex.what());
    }
    mj_forward(model_, data_);
  }

  // --- 기존의 render_once, add_axis_marker, init 함수들 유지 ---
  void init_glfw() {
    glfwInit();
    window_ = glfwCreateWindow(1200, 900, "Vive Tracker Precision Mode", nullptr, nullptr);
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);
  }

  void init_mujoco_visualization() {
    mjv_defaultCamera(&cam_); mjv_defaultOption(&opt_);
    mjv_defaultScene(&scene_); mjr_defaultContext(&context_);
    mjv_makeScene(model_, &scene_, 2000);
    mjr_makeContext(model_, &context_, mjFONTSCALE_150);
  }

  void handle_keyboard() {
    if (glfwGetKey(window_, GLFW_KEY_R) == GLFW_PRESS) {
      if (!r_key_was_down_) { reset_requested_ = true; r_key_was_down_ = true; }
    } else { r_key_was_down_ = false; }
  }

  void render_once() {
    int w, h; glfwGetFramebufferSize(window_, &w, &h);
    mjrRect viewport = {0, 0, w, h};
    mjv_updateScene(model_, data_, &opt_, nullptr, &cam_, mjCAT_ALL, &scene_);
    add_axis_marker(&data_->mocap_pos[3 * mocap_id_], &data_->mocap_quat[4 * mocap_id_]);
    mjr_render(viewport, &scene_, &context_);
    glfwSwapBuffers(window_);
  }

  void add_axis_marker(const mjtNum* pos, const mjtNum* quat) {
    if (scene_.ngeom + 3 >= scene_.maxgeom) return;
    mjtNum mat[9]; mju_quat2Mat(mat, quat);
    float colors[3][3] = {{1,0,0}, {0,1,0}, {0,0,1}};
    for(int i=0; i<3; ++i) {
      mjvGeom* g = scene_.geoms + scene_.ngeom++;
      mjv_initGeom(g, mjGEOM_ARROW, nullptr, nullptr, nullptr, nullptr);
      mjtNum end[3] = {pos[0]+0.2*mat[i], pos[1]+0.2*mat[3+i], pos[2]+0.2*mat[6+i]};
      mjv_connector(g, mjGEOM_ARROW, 0.01, pos, end);
      g->rgba[0]=colors[i][0]; g->rgba[1]=colors[i][1]; g->rgba[2]=colors[i][2]; g->rgba[3]=1;
    }
  }

  std::string target_frame_, source_frame_;
  std::unique_ptr<tf2_ros::Buffer> tf_buffer_;
  std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
  mjModel* model_ = nullptr; mjData* data_ = nullptr;
  int body_id_, mocap_id_;
  GLFWwindow* window_ = nullptr;
  mjvCamera cam_; mjvOption opt_; mjvScene scene_; mjrContext context_;
  bool initialized_ = false, reset_requested_ = false, r_key_was_down_ = false;
  tf2::Transform initial_tf_inv_;

  // 필터 인스턴스
  std::vector<OneEuroFilter> pos_filters_;
  std::vector<OneEuroFilter> quat_filters_;
};

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  if (argc < 4) return 1;
  try { std::make_shared<ViveMujocoViewer>(argv[1], argv[2], argv[3])->run(); }
  catch (const std::exception& e) { std::cerr << e.what() << std::endl; }
  rclcpp::shutdown();
  return 0;
}