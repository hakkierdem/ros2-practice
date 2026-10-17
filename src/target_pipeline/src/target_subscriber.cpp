#include "target_pipeline/target_subscriber.hpp"

TargetSubscriber :: TargetSubscriber() : Node("Target_subscriber") {

    auto topic_callback = [this](const geometry_msgs::msg::PoseStamped & msg){
        on_target(msg);
    };

    subscription_ =
      this->create_subscription<geometry_msgs::msg::PoseStamped>("pose_topic", 10, topic_callback);
}

void TargetSubscriber :: on_target(const geometry_msgs::msg::PoseStamped & msg) {

    RCLCPP_INFO_STREAM(
        this->get_logger(),
        "x = " << msg.pose.position.x
        << "y = " << msg.pose.position.y
        << "z = " << msg.pose.position.z
        << "frame_id = " << msg.header.frame_id
        );

}