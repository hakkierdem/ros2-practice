#include "target_pipeline/target_publisher.hpp"
#include <chrono>

TargetPublisher :: TargetPublisher() : Node("Target_publisher") {

    publisher_ = this->create_publisher<geometry_msgs::msg::PoseStamped>("pose_topic",10);
    timer_ = this->create_wall_timer(std::chrono::milliseconds(500), [this](){ publish_target(); });
}

void TargetPublisher :: publish_target() {

    auto message = geometry_msgs::msg::PoseStamped();
    message.header.stamp = this->now();
    message.header.frame_id = "observer";
    message.pose.position.x = 2;
    message.pose.position.y = 0;
    message.pose.position.z = 0;
    message.pose.orientation.w = 1.0;
    //RCLCPP_INFO(this->get_logger(), "publishing pose:" << message);
    this->publisher_->publish(message);
}