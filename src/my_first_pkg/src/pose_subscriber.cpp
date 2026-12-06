#include <memory>
#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include "turtlesim/msg/pose.hpp"

using std::placeholders::_1;

class PoseSubscriber : public rclcpp::Node
{
public:
  PoseSubscriber() : Node("pose_subscriber")
  {

    subscription_ = this->create_subscription<turtlesim::msg::Pose>(
      "/turtle1/pose", 10, std::bind(&PoseSubscriber::poseCallback, this, _1));

    center_x_ = this->declare_parameter("center_x", 5.544);
    center_y_ = this->declare_parameter("center_y", 5.544);
    radius_   = this->declare_parameter("radius", 2.0);
    threshold_ = this->declare_parameter("deviation_threshold", 0.3);


    RCLCPP_INFO(this->get_logger(), "位姿订阅者已启动，圆心(%.2f, %.2f) 半径%.2f",
                center_x_, center_y_, radius_);
  }

private:
  void poseCallback(const turtlesim::msg::Pose::SharedPtr msg)
  {
    
    RCLCPP_INFO(this->get_logger(), "当前位姿 -> x=%.3f, y=%.3f, theta=%.3f",
                msg->x, msg->y, msg->theta);

    double dx = msg->x - center_x_;
    double dy = msg->y - center_y_;
    double dist = std::sqrt(dx * dx + dy * dy);      
    double threshold_ = std::fabs(dist - radius_);         

    if (threshold_ > 0.3) {
      
      if (dist > radius_) 
      {
        RCLCPP_WARN(this->get_logger(),
                    "偏离圆心过远(%.2f)，需向内修正：增大角速度或减小线速度", dist);
      } 
      else 
      {
        RCLCPP_WARN(this->get_logger(),
                    "偏离圆心过近(%.2f)，需向外修正：减小角速度或增大线速度", dist);
      }
    }
  }

  rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscription_;
  double center_x_, center_y_, radius_, threshold_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<PoseSubscriber>());
  rclcpp::shutdown();
  return 0;
}
