cmake_minimum_required(VERSION 3.8)
project(robot_nodes)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 1. 找依赖
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(robot_interfaces REQUIRED)
find_package(std_msgs REQUIRED)

# 2. 发布端可执行文件
add_executable(status_publisher src/status_publisher.cpp)
ament_target_dependencies(status_publisher rclcpp robot_interfaces std_msgs)

# 3. 订阅端可执行文件
add_executable(status_subscriber src/status_subscriber.cpp)
ament_target_dependencies(status_subscriber rclcpp robot_interfaces std_msgs)

# 4. 安装可执行文件（关键：不 install，ros2 run 找不到）
install(TARGETS
  status_publisher
  status_subscriber
  DESTINATION lib/${PROJECT_NAME}
)

# 5. 导出依赖（让依赖本包的其他包能拿到）
ament_export_dependencies(rclcpp robot_interfaces)
ament_package()
