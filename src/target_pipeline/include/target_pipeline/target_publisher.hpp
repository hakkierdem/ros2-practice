#ifndef ROS2_PRACTICE_TARGET_PUBLISHER_HPP
#define ROS2_PRACTICE_TARGET_PUBLISHER_HPP

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"


class TargetPublisher : public rclcpp::Node
{
public:
    TargetPublisher();

private:

    void publish_target();

    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};


#endif //ROS2_PRACTICE_TARGET_PUBLISHER_HPP
