#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/exceptions.h"
#include "tf2/time.h"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"

using namespace std::chrono_literals;

class TrackerTfListener : public rclcpp::Node
{
public:
  TrackerTfListener()
  : Node("tracker_tf_listener"),
    tf_buffer_(this->get_clock()),
    tf_listener_(tf_buffer_)
  {
    this->declare_parameter<std::string>("target_frame", "libsurvive_world");
    this->declare_parameter<std::string>("source_frame", "LHR-1DABFAFF");

    target_frame_ = this->get_parameter("target_frame").as_string();
    source_frame_ = this->get_parameter("source_frame").as_string();

    timer_ = this->create_wall_timer(
      100ms, std::bind(&TrackerTfListener::onTimer, this));
  }

private:
  void onTimer()
  {
    try {
      if (!tf_buffer_.canTransform(
            target_frame_,
            source_frame_,
            tf2::TimePointZero,
            tf2::durationFromSec(0.5)))
      {
        RCLCPP_WARN_THROTTLE(
          this->get_logger(),
          *this->get_clock(),
          2000,
          "Waiting for transform %s -> %s",
          target_frame_.c_str(),
          source_frame_.c_str());
        return;
      }

      auto t = tf_buffer_.lookupTransform(
        target_frame_,
        source_frame_,
        tf2::TimePointZero);

      RCLCPP_INFO(
        this->get_logger(),
        "frame %s -> %s | pos=[%.4f, %.4f, %.4f], quat=[%.4f, %.4f, %.4f, %.4f]",
        target_frame_.c_str(),
        source_frame_.c_str(),
        t.transform.translation.x,
        t.transform.translation.y,
        t.transform.translation.z,
        t.transform.rotation.x,
        t.transform.rotation.y,
        t.transform.rotation.z,
        t.transform.rotation.w
      );
    } catch (const tf2::TransformException & ex) {
      RCLCPP_WARN_THROTTLE(
        this->get_logger(),
        *this->get_clock(),
        2000,
        "TF lookup failed: %s",
        ex.what());
    }
  }

  std::string target_frame_;
  std::string source_frame_;
  tf2_ros::Buffer tf_buffer_;
  tf2_ros::TransformListener tf_listener_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TrackerTfListener>());
  rclcpp::shutdown();
  return 0;
}