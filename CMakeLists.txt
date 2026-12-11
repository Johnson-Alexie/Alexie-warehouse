cmake_minimum_required(VERSION 3.18)
project(opencv_cmake_demo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})


add_executable(opencv_demo bullet_detect.cpp)

target_link_libraries(opencv_demo ${OpenCV_LIBS})