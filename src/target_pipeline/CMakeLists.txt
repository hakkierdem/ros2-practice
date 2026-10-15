cmake_minimum_required(VERSION 3.8)
project(target_pipeline)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)

add_executable(target_publisher_node
        main.cpp
        src/target_publisher.cpp
)

target_include_directories(target_publisher_node
        PRIVATE
        include
)

ament_target_dependencies(target_publisher_node rclcpp geometry_msgs)

install(TARGETS target_publisher_node
  DESTINATION lib/${PROJECT_NAME}
)
ament_package()
