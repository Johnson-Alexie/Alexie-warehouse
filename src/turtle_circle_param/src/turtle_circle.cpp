#include <chrono>
#include <memory>
#include <vector>
#include <algorithm>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

class CirclePublisher : public rclcpp::Node
{
public:
    CirclePublisher() : Node("circle_publisher")
    {
        // 声明参数（带默认值），只声明一次
        this->declare_parameter<double>("rate", 10.0);         // 发布频率 Hz
        this->declare_parameter<double>("max_linear", 2.0);    // 线速度上限 m/s
        this->declare_parameter<double>("max_angular", 1.0);   // 角速度上限 rad/s

        // 首次读取参数
        rate_        = this->get_parameter("rate").as_double();
        max_linear_  = this->get_parameter("max_linear").as_double();
        max_angular_ = this->get_parameter("max_angular").as_double();

        // 发布者
        pub_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);

        // 注册参数更新回调
        param_cb_handle_ = this->add_on_set_parameters_callback(
            std::bind(&CirclePublisher::on_param_update, this, std::placeholders::_1));

        // 按 rate 建定时器
        reset_timer();

        RCLCPP_INFO(this->get_logger(),
            "节点启动: rate=%.2fHz, max_linear=%.2f, max_angular=%.2f",
            rate_, max_linear_, max_angular_);
    }

private:
    // 参数回调：参数被 set 后自动触发
    rcl_interfaces::msg::SetParametersResult on_param_update(
        const std::vector<rclcpp::Parameter> & params)
    {
        rcl_interfaces::msg::SetParametersResult result;
        result.successful = true;

        bool rate_changed = false;

        for (const auto & p : params)   // 遍历这次被改动的参数
        {
            if (p.get_name() == "rate")
            {
                rate_ = p.as_double();
                rate_changed = true;
                RCLCPP_INFO(this->get_logger(), "参数 rate 更新为: %.2f Hz", rate_);
            }
            else if (p.get_name() == "max_linear")
            {
                max_linear_ = p.as_double();
                RCLCPP_INFO(this->get_logger(), "参数 max_linear 更新为: %.2f", max_linear_);
            }
            else if (p.get_name() == "max_angular")
            {
                max_angular_ = p.as_double();
                RCLCPP_INFO(this->get_logger(), "参数 max_angular 更新为: %.2f", max_angular_);
            }
        }

        // rate 改了 -> 重建定时器，让频率实时生效
        if (rate_changed && rate_ > 0.0)
        {
            reset_timer();
        }
        return result;
    }

    // 定时器回调：发布画圆速度
    void timer_callback()
    {
        auto msg = geometry_msgs::msg::Twist();

        // 半径固定为 1.0，用上限约束速度
        double radius  = 1.0;
        double linear  = std::min(max_linear_, 2.0);    //上限2.0
        double angular = std::min(max_angular_, linear / radius);

        msg.linear.x  = linear;
        msg.angular.z = angular;
        pub_->publish(msg);
    }

    // 重建定时器
    void reset_timer()
    {
        timer_ = this->create_wall_timer(
            std::chrono::duration<double>(1.0 / rate_),
            std::bind(&CirclePublisher::timer_callback, this));
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    OnSetParametersCallbackHandle::SharedPtr param_cb_handle_;

    double rate_;
    double max_linear_;
    double max_angular_;
};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<CirclePublisher>());
    rclcpp::shutdown();
    return 0;
}
