#include "target_pipeline/observer_tf_broadcaster.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/LinearMath/Quaternion.hpp"
#include <chrono>
#include <cmath>

ObserverTfBroadcaster :: ObserverTfBroadcaster() : Node("ObserverTfBroadcaster") {
    transform_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);
    start_time_ = this->now();
    previous_time_ = start_time_;
    broadcast_timer_ = this->create_wall_timer(std::chrono::milliseconds(100), [this](){ broadcast(); });

}

void ObserverTfBroadcaster :: broadcast() {

    const auto current_time = this->now();
    const double elapsed_seconds = (current_time - start_time_).seconds();
    const double dt = (current_time - previous_time_).seconds();
    double forward_speed = 0.5;
    geometry_msgs::msg::TransformStamped transform;

    tf2::Quaternion rotation;

    const double pi = std::acos(-1.0);
    const double yaw = pi / 2.0 + (pi / 12.0) * elapsed_seconds;

    rotation.setRPY(0.0,0.0,yaw);

    transform.transform.rotation.x = rotation.x();
    transform.transform.rotation.y = rotation.y();
    transform.transform.rotation.z = rotation.z();
    transform.transform.rotation.w = rotation.w();

    transform.header.stamp = current_time;
    transform.header.frame_id = "map";
    transform.child_frame_id = "observer";

    x_ += forward_speed * cos(yaw) * dt;
    y_ += forward_speed * sin(yaw) * dt;

    transform.transform.translation.x = x_;
    transform.transform.translation.y = y_;
    transform.transform.translation.z = 0.0;



    previous_time_ = current_time;
    transform_broadcaster_->sendTransform(transform);

}
