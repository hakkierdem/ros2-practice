#ifndef BUILD_CONTROL_PUBLISHER_HPP
#define BUILD_CONTROL_PUBLISHER_HPP

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"


class ControlPublisher : public rclcpp::Node
{
public:
    ControlPublisher();

private:

    void publish_velocity(double linear_x, double angular_z);

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;

    double forward_speed_;
    double turn_speed_;

    std::chrono::steady_clock::time_point start_time_;
    bool started_ = false;
};


#endif //BUILD_CONTROL_PUBLISHER_HPP
