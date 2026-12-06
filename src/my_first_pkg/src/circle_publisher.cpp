#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

class CirclePublisher : public rclcpp::Node
{
public:
    CirclePublisher() : Node("circle_publisher")
    {
        this->declare_parameter("timer_period", 0.1);       // 控制周期(s)
        this->declare_parameter("max_linear_speed", 2.0);   // 线速度上限
        this->declare_parameter("max_angular_speed", 1.0);  // 角速度上限

        timer_period_ = this->get_parameter("timer_period").as_double();
        max_linear_  = this->get_parameter("max_linear_speed").as_double();
        max_angular_ = this->get_parameter("max_angular_speed").as_double();
        
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>(
            "/turtle1/cmd_vel", 10);

        timer_ = this->create_wall_timer(
            std::chrono::duration<double>(timer_period_), 
            std::bind(&CirclePublisher::timer_callback, this));
    }

private:
    void timer_callback()
    {
        auto msg = geometry_msgs::msg::Twist();

        msg.linear.x = max_linear_;
        msg.angular.z = max_angular_;

        publisher_->publish(msg);
        RCLCPP_INFO(this->get_logger(), "发送: linear.x=%.2f, angular.z=%.2f",
                    msg.linear.x, msg.angular.z);
    }

    double timer_period_;
    double max_linear_;
    double max_angular_;

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<CirclePublisher>());
    rclcpp::shutdown();
    return 0;
}








