#include <cmath>                                        //数学函数库，要用 std::sin, std::cos
#include <memory>                                       //智能指针库，std::make_shared, std::shared_ptr 需要
#include <chrono>                                       //时间库，配合下面的 100ms 时间段字面量用

#include "rclcpp/rclcpp.hpp"                            //ROS2 C++ 总头文件 : Node 类、定时器、日志、spin 全在这
#include "geometry_msgs/msg/transform_stamped.hpp"      //变换消息类型 TransformStamped 的定义  发布 TF 的消息体就是它
#include "tf2_ros/transform_broadcaster.h"              //动态 TF 发布器  TransformBroadcaster 的头文件（注意是 transform，不是 static 那个）
#include "tf2/LinearMath/Quaternion.h"                  //tf2 的四元数类，用来把欧拉角 yaw 转成四元数

using namespace std::chrono_literals;

class DynamicTFNode : public rclcpp::Node
{
public:
    DynamicTFNode() : Node("dynamic_tf_node"),start_time_(this->now())
    {
        broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);
        timer_ = this->create_wall_timer(
            100ms, std::bind(&DynamicTFNode::timerCallback,this));
            RCLCPP_INFO(this->get_logger(),"动态 TF 节点已启动");
    }
private:
    void timerCallback()
    {
        double t = (this->now() - start_time_).seconds();

        double radius = 0.5;
        double omega = 0.3;

        double x   = radius * std::sin(omega * t);
        double y   = radius * (1.0 - std::cos(omega * t));
        double yaw = omega * t;

        geometry_msgs::msg::TransformStamped tf_msg;
        
        tf_msg.header.stamp = this->now();
        tf_msg.header.frame_id = "odom";
        tf_msg.child_frame_id = "base_link";

        tf_msg.transform.translation.x = x;
        tf_msg.transform.translation.y = y;
        tf_msg.transform.translation.z = 0.0;

        tf2::Quaternion q;
        q.setRPY(0.0, 0.0, yaw);

        tf_msg.transform.rotation.x = q.x();
        tf_msg.transform.rotation.y = q.y();
        tf_msg.transform.rotation.z = q.z();
        tf_msg.transform.rotation.w = q.w();
        
        broadcaster_->sendTransform(tf_msg);
        
        RCLCPP_INFO(this->get_logger(),
                    "odom->base_link x=%.3f y=%.3f yaw=%.3f",x,y,yaw);

        
    }
    rclcpp::Time start_time_;
    std::shared_ptr<tf2_ros::TransformBroadcaster> broadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DynamicTFNode>());
    rclcpp::shutdown();
    return 0;

    
}