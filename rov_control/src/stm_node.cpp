#include "rclcpp/rclcpp.hpp"

class STMNode : public rclcpp::Node {
public:
    STMNode() : Node("stm_node") {
        RCLCPP_INFO(this->get_logger(), "STM READY");
    }
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<STMNode>());
    rclcpp::shutdown();
}
