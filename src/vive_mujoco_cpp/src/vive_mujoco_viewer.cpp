#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <thread>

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
    std::cerr << "=== TF BUILD RUNNING ===" << std::endl;

    tf_buffer_ = std::make_unique<tf2_ros::Buffer>(this->get_clock());

    char error[1000] = "Could not load model";
    model_ = mj_loadXML(model_path.c_str(), nullptr, error, sizeof(error));
    if (!model_) {
      RCLCPP_FATAL(this->get_logger(), "mj_loadXML failed: %s", error);
      throw std::runtime_error("Failed to load MuJoCo XML");
    }

    data_ = mj_makeData(model_);
    if (!data_) {
      throw std::runtime_error("Failed to create mjData");
    }

    body_id_ = mj_name2id(model_, mjOBJ_BODY, "vive_tracker");
    if (body_id_ < 0) {
      throw std::runtime_error("Body 'vive_tracker' not found in XML");
    }

    mocap_id_ = model_->body_mocapid[body_id_];
    if (mocap_id_ < 0) {
      throw std::runtime_error("'vive_tracker' is not a mocap body");
    }

    init_glfw();
    init_mujoco_visualization();

    set_fallback_pose();
    mj_forward(model_, data_);

    RCLCPP_INFO(this->get_logger(), "MuJoCo model loaded");
    RCLCPP_INFO(this->get_logger(), "TF target: %s", target_frame_.c_str());
    RCLCPP_INFO(this->get_logger(), "TF source: %s", source_frame_.c_str());
    RCLCPP_INFO(this->get_logger(), "body_id = %d, mocap_id = %d", body_id_, mocap_id_);
    RCLCPP_INFO(this->get_logger(), "Press 'r' in the MuJoCo window to recapture initial pose.");
  }

  ~ViveMujocoViewer()
  {
    mjv_freeScene(&scene_);
    mjr_freeContext(&context_);

    if (window_) {
      glfwDestroyWindow(window_);
      glfwTerminate();
    }

    if (data_) {
      mj_deleteData(data_);
    }
    if (model_) {
      mj_deleteModel(model_);
    }
  }

  void run()
  {
    if (!tf_listener_) {
      tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);
    }

    while (rclcpp::ok() && !glfwWindowShouldClose(window_)) {
      glfwPollEvents();
      handle_keyboard();
      rclcpp::spin_some(shared_from_this());

      update_tracker_from_tf();
      render_once();

      std::this_thread::sleep_for(10ms);
    }
  }

private:
  void init_glfw()
  {
    if (!glfwInit()) {
      throw std::runtime_error("Could not initialize GLFW");
    }

    window_ = glfwCreateWindow(1200, 900, "Vive Tracker in MuJoCo", nullptr, nullptr);
    if (!window_) {
      glfwTerminate();
      throw std::runtime_error("Could not create GLFW window");
    }

    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);
  }

  void init_mujoco_visualization()
  {
    mjv_defaultCamera(&cam_);
    mjv_defaultOption(&opt_);
    mjv_defaultScene(&scene_);
    mjr_defaultContext(&context_);

    mjv_makeScene(model_, &scene_, 2000);
    mjr_makeContext(model_, &context_, mjFONTSCALE_150);

    cam_.type = mjCAMERA_FREE;
    cam_.azimuth = 90.0;
    cam_.elevation = -20.0;
    cam_.distance = 10.0;
    cam_.lookat[0] = 0.0;
    cam_.lookat[1] = 0.0;
    cam_.lookat[2] = 1.0;
  }

  void handle_keyboard()
  {
    if (glfwGetKey(window_, GLFW_KEY_R) == GLFW_PRESS) {
      if (!r_key_was_down_) {
        reset_requested_ = true;
        r_key_was_down_ = true;
        RCLCPP_INFO(this->get_logger(), "Recalibration requested.");
      }
    } else {
      r_key_was_down_ = false;
    }
  }

  void set_fallback_pose()
  {
    data_->mocap_pos[3 * mocap_id_ + 0] = 0.0;
    data_->mocap_pos[3 * mocap_id_ + 1] = 0.0;
    data_->mocap_pos[3 * mocap_id_ + 2] = 1.0;

    data_->mocap_quat[4 * mocap_id_ + 0] = 1.0;
    data_->mocap_quat[4 * mocap_id_ + 1] = 0.0;
    data_->mocap_quat[4 * mocap_id_ + 2] = 0.0;
    data_->mocap_quat[4 * mocap_id_ + 3] = 0.0;
  }

  void update_tracker_from_tf()
  {
    geometry_msgs::msg::TransformStamped t;

    try {
      t = tf_buffer_->lookupTransform(
        target_frame_,
        source_frame_,
        tf2::TimePointZero);

      tf2::Transform current_tf;
      tf2::fromMsg(t.transform, current_tf);

      if (reset_requested_) {
        initialized_ = false;
        reset_requested_ = false;
      }

      if (!initialized_) {
        initial_tf_ = current_tf;
        initial_tf_inv_ = initial_tf_.inverse();
        initialized_ = true;

        // 필터도 초기화
        x_f_ = 0.0;
        y_f_ = 0.0;
        z_f_ = 0.0;
        filter_initialized_ = true;

        RCLCPP_INFO(this->get_logger(), "Initial tracker pose captured.");
      }

      // 초기 자세 기준 보정
      tf2::Transform calibrated_tf = initial_tf_inv_ * current_tf;

      // 위치
      const double x = calibrated_tf.getOrigin().x();
      const double y = calibrated_tf.getOrigin().y();
      const double z = calibrated_tf.getOrigin().z();

      // 저역통과 필터
      const double alpha = 0.1;
      if (!filter_initialized_) {
        x_f_ = x;
        y_f_ = y;
        z_f_ = z;
        filter_initialized_ = true;
      } else {
        x_f_ = (1.0 - alpha) * x_f_ + alpha * x;
        y_f_ = (1.0 - alpha) * y_f_ + alpha * y;
        z_f_ = (1.0 - alpha) * z_f_ + alpha * z;
      }

      data_->mocap_pos[3 * mocap_id_ + 0] = x_f_;
      data_->mocap_pos[3 * mocap_id_ + 1] = y_f_;
      data_->mocap_pos[3 * mocap_id_ + 2] = -z_f_;

      // 회전
      tf2::Quaternion q_mj = calibrated_tf.getRotation();
      q_mj.normalize();

      // MuJoCo는 [w, x, y, z]
      data_->mocap_quat[4 * mocap_id_ + 0] = q_mj.w();
      data_->mocap_quat[4 * mocap_id_ + 1] = -q_mj.x();
      data_->mocap_quat[4 * mocap_id_ + 2] = q_mj.y();
      data_->mocap_quat[4 * mocap_id_ + 3] = q_mj.z();

      RCLCPP_INFO_THROTTLE(
        this->get_logger(),
        *this->get_clock(),
        1000,
        "calibrated pos=[%.3f, %.3f, %.3f], quat=[%.3f, %.3f, %.3f, %.3f]",
        x_f_, y_f_, z_f_,
        q_mj.x(), q_mj.y(), q_mj.z(), q_mj.w());

    } catch (const tf2::TransformException& ex) {
      RCLCPP_WARN_THROTTLE(
        this->get_logger(),
        *this->get_clock(),
        2000,
        "TF lookup failed: %s",
        ex.what());

      static int printed = 0;
      if (printed < 5) {
        std::cerr << "Known frames:\n" << tf_buffer_->allFramesAsString() << std::endl;
        printed++;
      }

      set_fallback_pose();
    }

    mj_forward(model_, data_);
  }

  void add_axis_marker(const mjtNum* pos, const mjtNum* quat)
  {
    if (scene_.ngeom + 3 >= scene_.maxgeom) {
      return;
    }

    const mjtNum axis_len = 0.20;
    const mjtNum axis_radius = 0.01;

    mjtNum mat[9];
    mju_quat2Mat(mat, quat);  // quat: w x y z

    mjtNum x_end[3] = {
      pos[0] + axis_len * mat[0],
      pos[1] + axis_len * mat[3],
      pos[2] + axis_len * mat[6]
    };

    mjtNum y_end[3] = {
      pos[0] + axis_len * mat[1],
      pos[1] + axis_len * mat[4],
      pos[2] + axis_len * mat[7]
    };

    mjtNum z_end[3] = {
      pos[0] + axis_len * mat[2],
      pos[1] + axis_len * mat[5],
      pos[2] + axis_len * mat[8]
    };

    {
      mjvGeom* g = scene_.geoms + scene_.ngeom++;
      mjv_initGeom(g, mjGEOM_ARROW, nullptr, nullptr, nullptr, nullptr);
      mjv_connector(g, mjGEOM_ARROW, axis_radius, pos, x_end);
      g->rgba[0] = 1.0f;
      g->rgba[1] = 0.0f;
      g->rgba[2] = 0.0f;
      g->rgba[3] = 1.0f;
    }

    {
      mjvGeom* g = scene_.geoms + scene_.ngeom++;
      mjv_initGeom(g, mjGEOM_ARROW, nullptr, nullptr, nullptr, nullptr);
      mjv_connector(g, mjGEOM_ARROW, axis_radius, pos, y_end);
      g->rgba[0] = 0.0f;
      g->rgba[1] = 1.0f;
      g->rgba[2] = 0.0f;
      g->rgba[3] = 1.0f;
    }

    {
      mjvGeom* g = scene_.geoms + scene_.ngeom++;
      mjv_initGeom(g, mjGEOM_ARROW, nullptr, nullptr, nullptr, nullptr);
      mjv_connector(g, mjGEOM_ARROW, axis_radius, pos, z_end);
      g->rgba[0] = 0.0f;
      g->rgba[1] = 0.0f;
      g->rgba[2] = 1.0f;
      g->rgba[3] = 1.0f;
    }
  }

  void render_once()
  {
    int width = 0;
    int height = 0;
    glfwGetFramebufferSize(window_, &width, &height);

    mjrRect viewport = {0, 0, width, height};

    mjv_updateScene(model_, data_, &opt_, nullptr, &cam_, mjCAT_ALL, &scene_);

    const mjtNum* pos = &data_->mocap_pos[3 * mocap_id_];
    const mjtNum* quat = &data_->mocap_quat[4 * mocap_id_];
    add_axis_marker(pos, quat);

    mjr_render(viewport, &scene_, &context_);
    glfwSwapBuffers(window_);
  }

private:
  std::string target_frame_;
  std::string source_frame_;

  std::unique_ptr<tf2_ros::Buffer> tf_buffer_;
  std::shared_ptr<tf2_ros::TransformListener> tf_listener_;

  mjModel* model_ = nullptr;
  mjData* data_ = nullptr;

  int body_id_ = -1;
  int mocap_id_ = -1;

  GLFWwindow* window_ = nullptr;
  mjvCamera cam_;
  mjvOption opt_;
  mjvScene scene_;
  mjrContext context_;

  // 초기 자세 기준 보정용
  bool initialized_ = false;
  bool reset_requested_ = false;
  bool r_key_was_down_ = false;
  bool filter_initialized_ = false;
  tf2::Transform initial_tf_;
  tf2::Transform initial_tf_inv_;

  // 저역통과 필터 상태
  double x_f_ = 0.0;
  double y_f_ = 0.0;
  double z_f_ = 0.0;
};

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);

  if (argc < 4) {
    std::fprintf(
      stderr,
      "Usage: ros2 run vive_mujoco_cpp vive_mujoco_viewer <model.xml> <target_frame> <source_frame>\n");
    return 1;
  }

  std::string model_path = argv[1];
  std::string target_frame = argv[2];
  std::string source_frame = argv[3];

  try {
    auto node = std::make_shared<ViveMujocoViewer>(model_path, target_frame, source_frame);
    node->run();
  } catch (const std::exception& e) {
    std::fprintf(stderr, "Error: %s\n", e.what());
    rclcpp::shutdown();
    return 1;
  }

  rclcpp::shutdown();
  return 0;
}