from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    # ===== 命令行入口 =====
    timer_period_arg = DeclareLaunchArgument(
        'timer_period', default_value='0.1')
    linear_arg = DeclareLaunchArgument(
        'max_linear_speed', default_value='2.0')
    angular_arg = DeclareLaunchArgument(
        'max_angular_speed', default_value='1.0')
    center_x_arg = DeclareLaunchArgument(
        'center_x', default_value='5.544')
    center_y_arg = DeclareLaunchArgument(
        'center_y', default_value='5.544')
    radius_arg = DeclareLaunchArgument(
        'radius', default_value='2.0')
    threshold_arg = DeclareLaunchArgument(
        'deviation_threshold', default_value='0.3')
    use_rviz_arg = DeclareLaunchArgument(
        'use_rviz', default_value='true',
        description='是否启动 rviz2')

    # ===== turtlesim =====
    turtlesim = Node(
        package='turtlesim',
        executable='turtlesim_node',
        output='screen',
    )

    # ===== 发布者：频率和限速从命令行来 =====
    circle_pub = Node(
        package='my_first_pkg',
        executable='circle_publisher',
        name='circle_publisher',
        output='screen',
        parameters=[{
            'timer_period':      LaunchConfiguration('timer_period'),
            'max_linear_speed':  LaunchConfiguration('max_linear_speed'),
            'max_angular_speed': LaunchConfiguration('max_angular_speed'),
        }],
    )

    # ===== 订阅者：圆心/半径/阈值从命令行来 =====
    pose_sub = Node(
        package='my_first_pkg',
        executable='pose_subscriber',
        name='pose_subscriber',
        output='screen',
        parameters=[{
            'center_x':            LaunchConfiguration('center_x'),
            'center_y':            LaunchConfiguration('center_y'),
            'radius':              LaunchConfiguration('radius'),
            'deviation_threshold': LaunchConfiguration('deviation_threshold'),
        }],
    )

    # ===== rviz2：开关控制 =====
    rviz = Node(
        package='rviz2',
        executable='rviz2',
        output='screen',
        condition=IfCondition(LaunchConfiguration('use_rviz')),
    )

    return LaunchDescription([
        timer_period_arg, linear_arg, angular_arg,
        center_x_arg, center_y_arg, radius_arg, threshold_arg,
        use_rviz_arg,
        turtlesim, circle_pub, pose_sub, rviz,
    ])
