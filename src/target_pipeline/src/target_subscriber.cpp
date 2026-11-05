#include "target_pipeline/target_subscriber.hpp"
#include <tf2/exceptions.hpp>
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
#include "tf2/time.hpp"


TargetSubscriber :: TargetSubscriber() :
    Node("Target_subscriber"),
    tf_buffer_(this->get_clock()),
    tf_listener_(tf_buffer_, this)
    {

    auto topic_callback = [this](const geometry_msgs::msg::PoseStamped & msg){
        on_target(msg);
    };

    subscription_ =
        this->create_subscription<geometry_msgs::msg::PoseStamped>("pose_topic", 10, topic_callback);

    transformed_target_publisher_ = this->create_publisher<geometry_msgs::msg::PoseStamped>("transformed_target",10);

    expected_frame_id_ =
        this->declare_parameter<std::string>("expected_frame_id","map");

    max_age_seconds_ = this->declare_parameter<double>("max_age_seconds", 2.0);
}

void TargetSubscriber :: on_target(const geometry_msgs::msg::PoseStamped & msg) {

    const rclcpp::Time message_time(msg.header.stamp);
    const double age = (this->now() - message_time).seconds();

    if (age > max_age_seconds_) {
        RCLCPP_WARN(
            this->get_logger(),
            "Message too old ; age: '%f'",
            age
        );
        return;
    }

    try {
        auto transformed_msg =
            tf_buffer_.transform(
                msg,
                expected_frame_id_,
                tf2::durationFromSec(0.3)
                );

        transformed_target_publisher_->publish(transformed_msg);

        RCLCPP_INFO_STREAM(
            this->get_logger(),
            "frame_id = " << transformed_msg.header.frame_id
            << "\nx = " << transformed_msg.pose.position.x
            << "\ny = " << transformed_msg.pose.position.y
            << "\nz = " << transformed_msg.pose.position.z
        );
    }
    catch (const tf2::TransformException & ex) {
        RCLCPP_WARN(
            this->get_logger(),
            "Transform failed: %s",
            ex.what()
        );
    }


}