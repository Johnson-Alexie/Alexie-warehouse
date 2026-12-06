from launch import LaunchDescription
from launch_ros.actions import Node
from launch.substitutions import PathJoinSubstitution
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    rviz_config = PathJoinSubstitution([
        FindPackageShare('delivery_robot'),
        'rviz',
        'delivery.rviz'
    ])

    return LaunchDescription([
        Node(
            package='delivery_server',
            executable='delivery_server',
            name='delivery_server',
            output='screen',
        ),
        Node(
            package='delivery_robot',
            executable='odom_robot',
            name='odom_robot',
            output='screen',
        ),
        Node(
            package='rviz2',
            executable='rviz2',
            name='rviz2',
            arguments=['-d', rviz_config],
            output='screen',
        ),
    ])
