#include <memory>
#include <chrono>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point_stamped.hpp"      //带坐标系和时间的点  PointStamped。为什么不用普通 Point？因为变换一个点必须知道 它在哪个坐标系 （frame_id）和 什么时候的 （stamp），普通 Point 没这俩信息，没法直接丢给 tf2 算
#include "tf2_ros/buffer.h"                         //TF 缓存  Buffer。它是个"存所有变换的仓库"，你把收到的 TF 都存进去，查询时从里面取
#include "tf2_ros/transform_listener.h"             //监听器  TransformListener。它负责 自动订阅 /tf 和 /tf_static ，把收到的变换往 Buffer 里塞。 Buffer 自己不会收数据，得靠 Listener 喂它。
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"  //关键！  它提供 tf_buffer_->transform(点消息, ...) 这类"消息类型和 tf2 对接"的能力。 没有这个头，对 PointStamped 调 transform 会编译报错 ，因为 tf2 默认不认识 ROS 消息类型，需要它做桥接

using namespace std::chrono_literals;

class QueryTfNode : public rclcpp::Node
{
public:
    QueryTfNode() : Node("query_tf_node")
    {
        tf_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
        tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

        timer_ = this->create_wall_timer(
            1s, std::bind(&QueryTfNode::timer_callback, this));

        RCLCPP_INFO(this->get_logger(), "查询 TF 节点已启动");
    }

private:
    void timer_callback()
    {
        geometry_msgs::msg::PointStamped point_lidar;
        point_lidar.header.frame_id = "lidar";
        point_lidar.header.stamp    = this->now();
        point_lidar.point.x = 5.0;
        point_lidar.point.y = 0.0;
        point_lidar.point.z = 0.0;

        try
        {
            if (tf_buffer_->canTransform(
                    "base_link", "lidar",
                    this->now(), 100ms))
            {
                geometry_msgs::msg::PointStamped point_base;
                point_base = tf_buffer_->transform(
                    point_lidar, "base_link", 100ms);

                RCLCPP_INFO(this->get_logger(),
                    "雷达系点 (%.2f, %.2f, %.2f) -> base_link 系点 (%.2f, %.2f, %.2f)",
                    point_lidar.point.x, point_lidar.point.y, point_lidar.point.z,
                    point_base.point.x, point_base.point.y, point_base.point.z);
            }
            else
            {
                RCLCPP_WARN(this->get_logger(),
                    "变换暂不可用，稍后重试");
            }
        }
        catch (const tf2::TransformException & ex)
        {
            RCLCPP_ERROR(this->get_logger(),
                "查询失败: %s", ex.what());
        }
    }

    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<QueryTfNode>());
    rclcpp::shutdown();
    return 0;
}
