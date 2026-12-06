#include "delivery_server.hpp"

using std::placeholders::_1;
using std::placeholders::_2;

DeliveryServer::DeliveryServer() : Node("delivery_server")
{
  order_srv_ = this->create_service<delivery_interfaces::srv::DeliveryOrder>(
    "/delivery_order",
    std::bind(&DeliveryServer::handleOrder, this, _1, _2));

  get_srv_ = this->create_service<delivery_interfaces::srv::GetOrder>(
    "/get_order",
    std::bind(&DeliveryServer::handleGetOrder, this, _1, _2));

  sign_srv_ = this->create_service<delivery_interfaces::srv::SignReceipt>(
    "/sign_receipt",
    std::bind(&DeliveryServer::handleSign, this, _1, _2));

  // ★ 新增：Marker 发布器 + 定时刷新
  marker_pub_ = this->create_publisher<visualization_msgs::msg::MarkerArray>(
    "/delivery_points", 10);
  marker_timer_ = this->create_wall_timer(
    std::chrono::milliseconds(500),
    std::bind(&DeliveryServer::publishMarkers, this));

  RCLCPP_INFO(this->get_logger(),
    "DeliveryServer ready: /delivery_order /get_order /sign_receipt /delivery_points");
}

void DeliveryServer::handleOrder(
  const std::shared_ptr<delivery_interfaces::srv::DeliveryOrder::Request> req,
  std::shared_ptr<delivery_interfaces::srv::DeliveryOrder::Response> res)
{
  std::lock_guard<std::mutex> lock(mtx_);
  Order o{req->order_id, req->x, req->y, req->item_name};
  queue_.push_back(o);
  active_orders_.push_back(o);   //加入可视化列表

  res->accepted = true;
  res->message = "已接单: " + o.order_id + "，当前排队 " +
                 std::to_string(queue_.size()) + " 单";
  RCLCPP_INFO(this->get_logger(), "新订单 %s -> (%.2f, %.2f)，队列 %zu 单",
              o.order_id.c_str(), o.x, o.y, queue_.size());
}

void DeliveryServer::handleGetOrder(
  const std::shared_ptr<delivery_interfaces::srv::GetOrder::Request> req,
  std::shared_ptr<delivery_interfaces::srv::GetOrder::Response> res)
{
  std::lock_guard<std::mutex> lock(mtx_);
  (void)req;
  if (queue_.empty()) {
    res->has_order = false;
    res->remaining = 0;
    RCLCPP_INFO(this->get_logger(), "取单: 队列为空");
    return;
  }
  Order o = queue_.front();
  queue_.pop_front();
  current_order_ = o.order_id;

  res->has_order = true;
  res->order_id = o.order_id;
  res->x = o.x;
  res->y = o.y;
  res->item_name = o.item_name;
  res->remaining = static_cast<int>(queue_.size());
  RCLCPP_INFO(this->get_logger(), "派单 %s -> (%.2f, %.2f)，剩余 %zu 单",
              o.order_id.c_str(), o.x, o.y, queue_.size());
}

void DeliveryServer::handleSign(
  const std::shared_ptr<delivery_interfaces::srv::SignReceipt::Request> req,
  std::shared_ptr<delivery_interfaces::srv::SignReceipt::Response> res)
{
  std::lock_guard<std::mutex> lock(mtx_);
  if (req->order_id == current_order_) {
    res->success = true;
    res->message = "签收成功: " + req->order_id;

    // 签收后从可视化列表移除
    for (auto it = active_orders_.begin(); it != active_orders_.end(); ++it) {
      if (it->order_id == req->order_id) {
        active_orders_.erase(it);
        break;
      }
    }
    RCLCPP_INFO(this->get_logger(), "签收 %s 成功", req->order_id.c_str());
  } else {
    res->success = false;
    res->message = "签收失败: 订单号不匹配";
    RCLCPP_WARN(this->get_logger(), "签收失败: %s", req->order_id.c_str());
  }
}

// 发布所有未完成配送点的球 + 文本标签
void DeliveryServer::publishMarkers()
{
  std::lock_guard<std::mutex> lock(mtx_);
  visualization_msgs::msg::MarkerArray arr;

  // 先清空上一帧的所有点
  visualization_msgs::msg::Marker del;
  del.action = visualization_msgs::msg::Marker::DELETEALL;
  arr.markers.push_back(del);

  for (size_t i = 0; i < active_orders_.size(); ++i) {
    const auto & o = active_orders_[i];

    // ---- 球体 ----
    visualization_msgs::msg::Marker m;
    m.header.frame_id = "odom";
    m.header.stamp = this->now();
    m.ns = "delivery";
    m.id = static_cast<int>(i);
    m.type = visualization_msgs::msg::Marker::SPHERE;
    m.action = visualization_msgs::msg::Marker::ADD;
    m.pose.position.x = o.x;
    m.pose.position.y = o.y;
    m.pose.position.z = 0.2;
    m.scale.x = m.scale.y = m.scale.z = 0.3;
    m.color.r = 1.0; m.color.g = 0.5; m.color.b = 0.0; m.color.a = 1.0;
    m.lifetime = rclcpp::Duration(1, 0);
    arr.markers.push_back(m);

    // ---- 文本标签 ----
    visualization_msgs::msg::Marker t;
    t.header.frame_id = "odom";
    t.header.stamp = this->now();
    t.ns = "delivery_text";
    t.id = static_cast<int>(100 + i);
    t.type = visualization_msgs::msg::Marker::TEXT_VIEW_FACING;
    t.action = visualization_msgs::msg::Marker::ADD;
    t.pose.position.x = o.x;
    t.pose.position.y = o.y;
    t.pose.position.z = 0.6;
    t.scale.z = 0.3;
    t.color.r = t.color.g = t.color.b = 1.0; t.color.a = 1.0;
    t.text = o.order_id + "\n" + o.item_name;
    t.lifetime = rclcpp::Duration(1, 0);
    arr.markers.push_back(t);
  }
  marker_pub_->publish(arr);
}
