#include "target_pipeline/observer_tf_broadcaster.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2/LinearMath/Quaternion.hpp"
#include <chrono>
#include <cmath>

ObserverTfBroadcaster :: ObserverTfBroadcaster() : Node("ObserverTfBroadcaster") {
    transform_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);
    broadcast_timer_ = this->create_wall_timer(std::chrono::milliseconds(100), [this](){ broadcast(); });
}

void ObserverTfBroadcaster :: broadcast() {

    geometry_msgs::msg::TransformStamped transform;

    transform.header.stamp = this->now();
    transform.header.frame_id = "map";
    transform.child_frame_id = "observer";

    transform.transform.translation.x = observer_x_;
    transform.transform.translation.y = 1.0;
    transform.transform.translation.z = 0.0;

    tf2::Quaternion rotation;
    rotation.setRPY(0.0,0.0,std::acos(-1.0)/2.0);

    transform.transform.rotation.x = rotation.x();
    transform.transform.rotation.y = rotation.y();
    transform.transform.rotation.z = rotation.z();
    transform.transform.rotation.w = rotation.w();

    transform_broadcaster_->sendTransform(transform);
    observer_x_ += 0.05;

}
