#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "robot_interfaces/msg/robot_status.hpp"

using std::placeholders::_1;

class StatusSubscriber : public rclcpp::Node
{
public:
  StatusSubscriber() : Node("status_subscriber")
  {
    subscription_ = this->create_subscription<robot_interfaces::msg::RobotStatus>(
      "robot_status", 10,
      std::bind(&StatusSubscriber::topic_callback, this, _1));

    RCLCPP_INFO(this->get_logger(), "Subscriber started, listening on /robot_status");
  }

private:
  void topic_callback(const robot_interfaces::msg::RobotStatus::SharedPtr msg) const
  {
    RCLCPP_INFO(this->get_logger(),
                "Recv x=%.3f y=%.3f yaw=%.3f linear_v=%.3f angular_v=%.3f",
                msg->x, msg->y, msg->yaw, msg->linear_v, msg->angular_v);
  }

  rclcpp::Subscription<robot_interfaces::msg::RobotStatus>::SharedPtr subscription_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StatusSubscriber>());
  rclcpp::shutdown();
  return 0;
}
