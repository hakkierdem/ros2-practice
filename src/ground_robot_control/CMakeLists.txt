cmake_minimum_required(VERSION 3.8)
project(ground_robot_control)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)

add_executable(velocity_publisher
        publisher_main.cpp
        src/control_publisher.cpp
)

target_include_directories(velocity_publisher
        PRIVATE
        include
)

ament_target_dependencies(velocity_publisher rclcpp geometry_msgs)


install(DIRECTORY launch worlds maps config
        DESTINATION share/${PROJECT_NAME}
)

ament_package()
