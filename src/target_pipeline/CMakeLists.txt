cmake_minimum_required(VERSION 3.8)
project(target_pipeline)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)

add_executable(target_publisher_node
        publisher_main.cpp
        src/target_publisher.cpp
)

target_include_directories(target_publisher_node
        PRIVATE
        include
)

ament_target_dependencies(target_publisher_node rclcpp geometry_msgs)

add_executable(target_subscriber_node
        subscriber_main.cpp
        src/target_subscriber.cpp
)

target_include_directories(target_subscriber_node
        PRIVATE
        include
)

ament_target_dependencies(target_subscriber_node rclcpp geometry_msgs tf2_ros tf2_geometry_msgs)


add_executable(observer_tf2_broadcaster
        observer_tf_main.cpp
        src/observer_tf_broadcaster.cpp
)

target_include_directories(observer_tf2_broadcaster
        PRIVATE
        include
)

ament_target_dependencies(observer_tf2_broadcaster rclcpp geometry_msgs tf2_ros tf2_geometry_msgs)

install(TARGETS
        target_publisher_node
        target_subscriber_node
        observer_tf2_broadcaster
        DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
