#ifndef BUILD_TARGET_SUBSCRIBER_HPP
#define BUILD_TARGET_SUBSCRIBER_HPP

#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/transform_listener.hpp"
#include "tf2_ros/buffer.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include <string>


class TargetSubscriber : public rclcpp::Node
{
public:
    TargetSubscriber();

private:

    void on_target(const geometry_msgs::msg::PoseStamped & msg);

    rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr subscription_;

    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr transformed_target_publisher_;

    std::string expected_frame_id_;
    double max_age_seconds_;
    tf2_ros::Buffer tf_buffer_;
    tf2_ros::TransformListener tf_listener_;

};



#endif //BUILD_TARGET_SUBSCRIBER_HPP
