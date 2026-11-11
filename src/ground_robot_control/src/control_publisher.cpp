#include "ground_robot_control/control_publisher.hpp"
#include <chrono>

ControlPublisher :: ControlPublisher() : Node("control_publisher") {

    forward_speed_ = this->declare_parameter("forward_speed",0.2);
    turn_speed_ = this->declare_parameter("turn_speed",0.0);

    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel",10);
    timer_ = this->create_wall_timer(std::chrono::milliseconds(500), [this]() {
        const auto now = std::chrono::steady_clock::now();

        if (!started_) {
            start_time_ = now;
            started_ = true;
        }
        const auto elapsed = now - start_time_;

        if (elapsed < std::chrono::seconds{2}) {
            publish_velocity(forward_speed_, turn_speed_);
        } else {
            publish_velocity(0.0, 0.0);
            timer_->cancel();
        }
    });
}

void ControlPublisher :: publish_velocity(double linear_x, double angular_z) {

    auto message = geometry_msgs::msg::Twist();
    message.linear.x = linear_x;
    message.angular.z = angular_z;
    //RCLCPP_INFO(this->get_logger(), "publishing pose:" << message);
    this->publisher_->publish(message);
}