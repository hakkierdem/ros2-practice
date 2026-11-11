#include "ground_robot_control/control_publisher.hpp"
#include <memory>

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ControlPublisher>());
    rclcpp::shutdown();
    return 0;
}