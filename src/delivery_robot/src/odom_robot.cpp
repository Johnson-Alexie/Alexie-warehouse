#include "odom_robot.hpp"
#include <tf2/LinearMath/Quaternion.h>
#include <cmath>

using namespace std::chrono_literals;

OdomRobot::OdomRobot() : Node("odom_robot"), gen_(std::random_device{}()), noise_(0.0, 1.0)
{
  x_ = this->declare_parameter("init_x", 0.0);
  y_ = this->declare_parameter("init_y", 0.0);
  yaw_ = this->declare_parameter("init_yaw", 0.0);
  linear_speed_ = this->declare_parameter("linear_speed", 0.5);
  angular_speed_ = this->declare_parameter("angular_speed", 1.0);
  noise_std_ = this->declare_parameter("noise_std", 0.02);
  arrive_threshold_ = this->declare_parameter("arrive_threshold", 0.1);

  odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>("/odom", 10);
  state_pub_ = this->create_publisher<delivery_interfaces::msg::RobotState>("/robot_state", 10);
  tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);

  get_client_ = this->create_client<delivery_interfaces::srv::GetOrder>("/get_order");
  sign_client_ = this->create_client<delivery_interfaces::srv::SignReceipt>("/sign_receipt");

  last_time_ = this->now();
  next_request_time_ = this->now();
  timer_ = this->create_wall_timer(50ms, std::bind(&OdomRobot::timerCallback, this));

  RCLCPP_INFO(this->get_logger(), "OdomRobot started (IDLE), waiting for orders...");
}

void OdomRobot::requestNextOrder()
{
  if (waiting_get_ || !get_client_->service_is_ready()) return;
  auto req = std::make_shared<delivery_interfaces::srv::GetOrder::Request>();
  req->requester = this->get_name();
  waiting_get_ = true;
  get_client_->async_send_request(req,
    [this](rclcpp::Client<delivery_interfaces::srv::GetOrder>::SharedFuture future) {
      auto res = future.get();
      waiting_get_ = false;
      if (res->has_order) {
        target_id_ = res->order_id;
        target_x_ = res->x;
        target_y_ = res->y;
        state_ = State::MOVING;
        RCLCPP_INFO(this->get_logger(), "接到订单 %s -> (%.2f, %.2f)，剩余 %d 单",
                    target_id_.c_str(), target_x_, target_y_, res->remaining);
      } else {
        next_request_time_ = this->now() + rclcpp::Duration(2, 0);  // 2s 后再请求
      }
    });
}

void OdomRobot::doSign()
{
  auto req = std::make_shared<delivery_interfaces::srv::SignReceipt::Request>();
  req->order_id = target_id_;
  sign_client_->async_send_request(req,
    [this](rclcpp::Client<delivery_interfaces::srv::SignReceipt>::SharedFuture future) {
      auto res = future.get();
      if (res->success) {
        RCLCPP_INFO(this->get_logger(), "签收完成: %s", target_id_.c_str());
      } else {
        RCLCPP_WARN(this->get_logger(), "签收失败: %s", res->message.c_str());
      }
      state_ = State::IDLE;
      next_request_time_ = this->now();
    });
}

void OdomRobot::timerCallback()
{
  rclcpp::Time now = this->now();
  double dt = (now - last_time_).seconds();
  last_time_ = now;
  if (dt <= 0.0 || dt > 1.0) dt = 0.05;

  double v = 0.0, w = 0.0;
  double dist = 0.0;

  // ---- 状态机 ----
  if (state_ == State::IDLE) {
    if (now >= next_request_time_) requestNextOrder();
  } else if (state_ == State::MOVING) {
    double dx = target_x_ - x_;
    double dy = target_y_ - y_;
    dist = std::hypot(dx, dy);
    if (dist > arrive_threshold_) {
      double err = std::atan2(dy, dx) - yaw_;
      while (err > M_PI)  err -= 2.0 * M_PI;
      while (err < -M_PI) err += 2.0 * M_PI;
      w = std::clamp(err * 1.5, -angular_speed_, angular_speed_);
      v = std::abs(err) > 0.5 ? 0.0 : linear_speed_;
    } else {
      v = 0.0; w = 0.0;
      state_ = State::SIGNING;
      doSign();
    }
  } else if (state_ == State::SIGNING) {
    v = 0.0; w = 0.0;   // 等待签收返回
  }

  // ---- 积分 ----
  x_ += v * std::cos(yaw_) * dt;
  y_ += v * std::sin(yaw_) * dt;
  yaw_ += w * dt;
  while (yaw_ > M_PI)  yaw_ -= 2.0 * M_PI;
  while (yaw_ < -M_PI) yaw_ += 2.0 * M_PI;

  // ---- 里程计噪声 ----
  double ox = x_ + noise_std_ * noise_(gen_);
  double oy = y_ + noise_std_ * noise_(gen_);
  double oyaw = yaw_ + noise_std_ * noise_(gen_);

  // ---- /odom ----
  nav_msgs::msg::Odometry odom;
  odom.header.stamp = now;
  odom.header.frame_id = "odom";
  odom.child_frame_id = "base_footprint";
  odom.pose.pose.position.x = ox;
  odom.pose.pose.position.y = oy;
  tf2::Quaternion q;
  q.setRPY(0, 0, oyaw);
  odom.pose.pose.orientation.x = q.x();
  odom.pose.pose.orientation.y = q.y();
  odom.pose.pose.orientation.z = q.z();
  odom.pose.pose.orientation.w = q.w();
  odom.twist.twist.linear.x = v;
  odom.twist.twist.angular.z = w;
  odom_pub_->publish(odom);

  // ---- TF ----
  geometry_msgs::msg::TransformStamped t;
  t.header.stamp = now;
  t.header.frame_id = "odom";
  t.child_frame_id = "base_footprint";
  t.transform.translation.x = ox;
  t.transform.translation.y = oy;
  t.transform.translation.z = 0.0;
  t.transform.rotation.x = q.x();
  t.transform.rotation.y = q.y();
  t.transform.rotation.z = q.z();
  t.transform.rotation.w = q.w();
  tf_broadcaster_->sendTransform(t);

  // ---- /robot_state ----
  delivery_interfaces::msg::RobotState st;
  st.state = (state_ == State::IDLE) ? "IDLE" :
             (state_ == State::MOVING) ? "MOVING" :
             (state_ == State::SIGNING) ? "SIGNING" : "ARRIVED";
  st.current_target = target_id_;
  st.x = ox; st.y = oy; st.yaw = oyaw;
  st.distance_left = dist;
  st.queue_size = -1;   // 该字段留待服务端再查询，先置 -1
  state_pub_->publish(st);
}
