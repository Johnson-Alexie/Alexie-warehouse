#include <chrono>
#include <memory>
#include <random>
#include <algorithm>              //  std::clamp 需要
#include <cmath>                  //  std::sin/std::cos/std::abs 需要
#include "rclcpp/rclcpp.hpp"
#include "robot_interfaces/msg/robot_status.hpp"
using namespace std::chrono_literals;

class StatusPublisher : public rclcpp::Node
{
public:
  StatusPublisher() : Node("status_publisher"), engine_(std::random_device{}())
  {
    // 参数：发布频率（Hz）
    double freq = this->declare_parameter("publish_freq", 10.0);
    // 参数：噪声标准差
    double noise_std = this->declare_parameter("noise_std", 0.05);

    //  参数合法性校验，非法值回退到安全默认值
    if (freq <= 0.0) {
      RCLCPP_WARN(this->get_logger(), "publish_freq must be > 0, fallback to 10.0");
      freq = 10.0;
    }
    if (noise_std <= 0.0) {
      RCLCPP_WARN(this->get_logger(), "noise_std must be > 0, fallback to 0.05");
      noise_std = 0.05;
    }

    //  保存噪声标准差与积分步长为成员，供回调使用
    noise_std_ = noise_std;
    dt_ = 1.0 / freq;                                  //  积分步长 = 定时器实际周期

    noise_generator_ = std::normal_distribution<double>(0.0, noise_std);
    publisher_ = this->create_publisher<robot_interfaces::msg::RobotStatus>("robot_status", 10);

    //  周期直接用 dt_ 计算，保证与积分步长同源
    auto period = std::chrono::duration<double>(dt_);
    timer_ = this->create_wall_timer(
      std::chrono::duration_cast<std::chrono::milliseconds>(period),
      std::bind(&StatusPublisher::timer_callback, this));

    RCLCPP_INFO(this->get_logger(), "Publishing at %.1f Hz, noise_std=%.3f", freq, noise_std);
  }

private:
  void timer_callback()
  {
    auto msg = robot_interfaces::msg::RobotStatus();

    //  填 header，时间戳 + 坐标系（位姿是世界量，用 odom）
    msg.header.stamp    = this->now();
    msg.header.frame_id = "odom";

    //  每个量独立采噪声，避免误差完全相关
    double n_x   = sample_noise();
    double n_y   = sample_noise();
    double n_yaw = sample_noise();
    double n_v   = sample_noise();
    double n_w   = sample_noise();

    msg.x    = x_   + n_x;
    msg.y    = y_   + n_y;
    msg.yaw  = yaw_ + n_yaw;
    msg.linear_v  = 0.5 + n_v * 0.1;
    msg.angular_v = 0.2 + n_w * 0.1;

    publisher_->publish(msg);

    //  修改：用成员 dt_ 积分，新增 y 方向运动学（cos/sin 分解）
    x_   += msg.linear_v * std::cos(yaw_) * dt_;
    y_   += msg.linear_v * std::sin(yaw_) * dt_;
    yaw_ += msg.angular_v * dt_;

    //  累计总路程
    distance_ += std::abs(msg.linear_v) * dt_;

    
    RCLCPP_INFO(this->get_logger(),
                 "Publish x=%.3f y=%.3f yaw=%.3f v=%.3f w=%.3f, dist=%.3f",
                 msg.x, msg.y, msg.yaw, msg.linear_v, msg.angular_v, distance_);
  }

  //  采样噪声并截断到 ±3σ，杜绝极端离群值
  double sample_noise()
  {
    double n = noise_generator_(engine_);
    return std::clamp(n, -3.0 * noise_std_, 3.0 * noise_std_);
  }

  rclcpp::Publisher<robot_interfaces::msg::RobotStatus>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  std::default_random_engine engine_;
  std::normal_distribution<double> noise_generator_;

  //  噪声标准差、积分步长、累计路程
  double noise_std_{0.05};
  double dt_{0.1};
  double distance_{0.0};

  double x_{0.0}, y_{0.0}, yaw_{0.0};
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StatusPublisher>());
  rclcpp::shutdown();
  return 0;
}
