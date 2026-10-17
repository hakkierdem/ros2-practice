#include "rclcpp/rclcpp.hpp"
#include "target_pipeline/target_subscriber.hpp"
#include <memory>

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TargetSubscriber>());
    rclcpp::shutdown();
    return 0;
}