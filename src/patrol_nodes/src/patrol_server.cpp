#include <memory>
#include <cmath>

#include "rclcpp/rclcpp.hpp"
#include "turtlesim/msg/pose.hpp"
#include "robot_interfaces/srv/patrol.hpp"

using Patrol = robot_interfaces::srv::Patrol;

class PatrolServer : public rclcpp::Node
{
public:
  PatrolServer() : Node("patrol_server")
  {
    // 1) 订阅 turtlesim 一直在发的位姿，存下最新值
    pose_sub_ = this->create_subscription<turtlesim::msg::Pose>(
      "/turtle1/pose", 10,
      [this](const turtlesim::msg::Pose::SharedPtr msg) {
        current_pose_ = *msg;   // 每来一条就更新，海龟不动就一直是同一个值
        has_pose_ = true;
      });

    // 2) 创建服务，收到请求时用最新位姿算距离
    service_ = this->create_service<Patrol>(
      "patrol_target",
      [this](const std::shared_ptr<Patrol::Request> req,
             std::shared_ptr<Patrol::Response> res) {
        if (!has_pose_)     //has_pose_ == true !has_pose_ == false
        {
          RCLCPP_WARN(this->get_logger(), "还没收到位姿，先启动 turtlesim_node");
          res->arrived = false;
          res->remaining_distance = -1.0;
          return;
        }
        double dx = req->target_x - current_pose_.x;
        double dy = req->target_y - current_pose_.y;
        double dist = std::sqrt(dx * dx + dy * dy);
        res->remaining_distance = dist;
        res->arrived = (dist < 0.2);

        RCLCPP_INFO(this->get_logger(),
          "目标(%.2f, %.2f) 当前(%.2f, %.2f) 距离=%.3f 到达=%s",
          req->target_x, req->target_y, current_pose_.x, current_pose_.y,
          dist, res->arrived ? "true" : "false");
      });

    RCLCPP_INFO(this->get_logger(), "patrol_server 已启动，等待服务请求...");
  }

private:
  rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr pose_sub_;
  rclcpp::Service<Patrol>::SharedPtr service_;
  turtlesim::msg::Pose current_pose_;
  bool has_pose_ = false;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<PatrolServer>());
  rclcpp::shutdown();
  return 0;
}
