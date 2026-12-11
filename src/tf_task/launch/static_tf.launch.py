from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
        lidar_tf = Node(
                package='tf2_ros',
                executable='static_transform_publisher',
                name='base_to_lidar',
                arguments=['0.3','0','0.5','0','0','0','base_link','lidar']
        )

        imu_tf =  Node(
                package='tf2_ros',
                executable='static_transform_publisher',
                name='base_to_imu',
                arguments=['0','0','0.1','0','0','0','base_link','imu']
        )

        dynamic_tf = Node(
                package='tf_task',
                executable='dynamic_tf_node',
                name='dynamic_tf_node'
        )

        query_tf = Node(
                package='tf_task',
                executable='query_tf_node',
                name='query_tf_node'
        )   


        return LaunchDescription([lidar_tf,
                                  imu_tf,
                                  dynamic_tf,
                                  query_tf,
                                ])