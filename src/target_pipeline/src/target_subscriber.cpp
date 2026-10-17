#include "target_pipeline/target_subscriber.hpp"

TargetSubscriber :: TargetSubscriber() : Node("Target_subscriber") {

    auto topic_callback = [this](const geometry_msgs::msg::PoseStamped & msg){
        on_target(msg);
    };

    subscription_ =
        this->create_subscription<geometry_msgs::msg::PoseStamped>("pose_topic", 10, topic_callback);

    expected_frame_id_ =
        this->declare_parameter<std::string>("expected_frame_id","map");

    max_age_seconds_ = this->declare_parameter<double>("max_age_seconds", 2.0);
}

void TargetSubscriber :: on_target(const geometry_msgs::msg::PoseStamped & msg) {

    if (msg.header.frame_id != expected_frame_id_) {
        RCLCPP_WARN(
            this->get_logger(),
            "Unsupported msg frame id: '%s'",
            msg.header.frame_id.c_str()
        );
        return;
    }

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

    RCLCPP_INFO_STREAM(
    this->get_logger(),
    "\nx = " << msg.pose.position.x << "\n"
    << "y = " << msg.pose.position.y << "\n"
    << "z = " << msg.pose.position.z << "\n"
    << "frame_id = " << msg.header.frame_id << "\n"
    );
}