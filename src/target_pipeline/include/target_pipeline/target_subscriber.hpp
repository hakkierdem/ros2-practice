#ifndef BUILD_TARGET_SUBSCRIBER_HPP
#define BUILD_TARGET_SUBSCRIBER_HPP

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include <string>


class TargetSubscriber : public rclcpp::Node
{
public:
    TargetSubscriber();

private:

    void on_target(const geometry_msgs::msg::PoseStamped & msg);

    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr subscription_;
    std::string expected_frame_id_;
    double max_age_seconds_;

};



#endif //BUILD_TARGET_SUBSCRIBER_HPP
