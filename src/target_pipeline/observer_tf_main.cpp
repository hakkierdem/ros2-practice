#include "rclcpp/rclcpp.hpp"
#include "target_pipeline/observer_tf_broadcaster.hpp"
#include <memory>

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ObserverTfBroadcaster>());
    rclcpp::shutdown();
    return 0;
}
