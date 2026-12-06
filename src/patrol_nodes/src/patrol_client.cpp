#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "robot_interfaces/srv/patrol.hpp"

using namespace std::chrono_literals;
using Patrol = robot_interfaces::srv::Patrol;

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);

  auto node = rclcpp::Node::make_shared("patrol_client");   //节点名

  // 创建服务客户端
  auto client = node->create_client<Patrol>("patrol_target");   //服务名(服务端客户端一致)

  // 等服务器上线（最多等 5 秒）
  if (!client->wait_for_service(5s)) {
    RCLCPP_ERROR(node->get_logger(), "等待服务 /patrol_target 超时");
    rclcpp::shutdown();
    return 1;
  }

  // 构造请求
  auto request = std::make_shared<Patrol::Request>();
  request->target_x = 8.0;
  request->target_y = 8.0;

  RCLCPP_INFO(node->get_logger(),
    "发送目标: (%.2f, %.2f)", request->target_x, request->target_y);

  // 异步发送请求，等待结果
  auto future = client->async_send_request(request);

  if (rclcpp::spin_until_future_complete(node, future) ==
      rclcpp::FutureReturnCode::SUCCESS)
  {
    auto response = future.get();
    RCLCPP_INFO(node->get_logger(),
      "服务返回: arrived=%s, 剩余距离=%.3f",
      response->arrived ? "true" : "false",
      response->remaining_distance);
  } else {
    RCLCPP_ERROR(node->get_logger(), "调用服务失败");
  }

  rclcpp::shutdown();
  return 0;
}
