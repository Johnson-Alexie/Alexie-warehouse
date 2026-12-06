#ifndef ODOM_ROBOT_HPP
#define ODOM_ROBOT_HPP

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <random>
#include "delivery_interfaces/srv/get_order.hpp"
#include "delivery_interfaces/srv/sign_receipt.hpp"
#include "delivery_interfaces/msg/robot_state.hpp"

class OdomRobot : public rclcpp::Node
{
public:
  OdomRobot();

private:
  void timerCallback();
  void requestNextOrder();        // 异步调用 GetOrder
  void doSign();                  // 异步调用 SignReceipt

  enum class State { IDLE, MOVING, ARRIVED, SIGNING };
  State state_ = State::IDLE;

  double x_, y_, yaw_;
  double target_x_, target_y_;
  double linear_speed_, angular_speed_, noise_std_, arrive_threshold_;
  std::string target_id_;

  std::mt19937 gen_;
  std::normal_distribution<double> noise_;

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;
  rclcpp::Publisher<delivery_interfaces::msg::RobotState>::SharedPtr state_pub_;
  std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
  rclcpp::Time last_time_;

  rclcpp::Client<delivery_interfaces::srv::GetOrder>::SharedPtr get_client_;
  rclcpp::Client<delivery_interfaces::srv::SignReceipt>::SharedPtr sign_client_;
  bool waiting_get_ = false;
  rclcpp::Time next_request_time_;
};

#endif

