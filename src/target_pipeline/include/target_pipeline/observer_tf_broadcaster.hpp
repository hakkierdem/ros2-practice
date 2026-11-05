#ifndef BUILD_OBSERVER_TF_BROADCASTER_HPP
#define BUILD_OBSERVER_TF_BROADCASTER_HPP

#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/transform_broadcaster.hpp"

#include <memory>


class ObserverTfBroadcaster : public rclcpp::Node
{
public:
    ObserverTfBroadcaster();

private:

    void broadcast();

    std::unique_ptr<tf2_ros::TransformBroadcaster> transform_broadcaster_;
    rclcpp::TimerBase::SharedPtr broadcast_timer_;

    double observer_x_ = 3.0;
};



#endif //BUILD_OBSERVER_TF_BROADCASTER_HPP
