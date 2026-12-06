#ifndef DELIVERY_SERVER_HPP
#define DELIVERY_SERVER_HPP

#include <rclcpp/rclcpp.hpp>
#include <deque>
#include <vector>
#include <mutex>
#include <chrono>
#include <visualization_msgs/msg/marker_array.hpp>   // ★ 新增
#include "delivery_interfaces/srv/delivery_order.hpp"
#include "delivery_interfaces/srv/get_order.hpp"
#include "delivery_interfaces/srv/sign_receipt.hpp"

struct Order
{
  std::string order_id;
  double x;
  double y;
  std::string item_name;
};

class DeliveryServer : public rclcpp::Node
{
public:
  DeliveryServer();

private:
  void handleOrder(
    const std::shared_ptr<delivery_interfaces::srv::DeliveryOrder::Request> req,
    std::shared_ptr<delivery_interfaces::srv::DeliveryOrder::Response> res);
  void handleGetOrder(
    const std::shared_ptr<delivery_interfaces::srv::GetOrder::Request> req,
    std::shared_ptr<delivery_interfaces::srv::GetOrder::Response> res);
  void handleSign(
    const std::shared_ptr<delivery_interfaces::srv::SignReceipt::Request> req,
    std::shared_ptr<delivery_interfaces::srv::SignReceipt::Response> res);

  void publishMarkers();   

  std::deque<Order> queue_;
  std::vector<Order> active_orders_;   //  未完成订单（用于画点）
  std::mutex mtx_;
  std::string current_order_;

  rclcpp::Service<delivery_interfaces::srv::DeliveryOrder>::SharedPtr order_srv_;
  rclcpp::Service<delivery_interfaces::srv::GetOrder>::SharedPtr get_srv_;
  rclcpp::Service<delivery_interfaces::srv::SignReceipt>::SharedPtr sign_srv_;

  rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr marker_pub_;   // ★ 新增
  rclcpp::TimerBase::SharedPtr marker_timer_;                                       // ★ 新增
};

#endif

