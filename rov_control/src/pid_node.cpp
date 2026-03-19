#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"

class PIDNode : public rclcpp::Node {
public:
    PIDNode() : Node("pid_node") {

        sub_ = create_subscription<std_msgs::msg::Float64>(
            "/angle", 10,
            std::bind(&PIDNode::callback, this, std::placeholders::_1));

        pub_ = create_publisher<std_msgs::msg::Float64>("/control", 10);

        // PID gains 
        Kp = 5.0;
        Ki = 0.0;
        Kd = 1.0;

        prev_error = 0.0;
        integral = 0.0;
    }

private:
    double Kp, Ki, Kd;
    double prev_error;
    double integral;
    rclcpp::Time last_time;

    void callback(std_msgs::msg::Float64::SharedPtr msg) {

        double angle = msg->data;
        double setpoint = 0.0;

        double error = setpoint - angle;

        auto current_time = now();

        
        if (last_time.nanoseconds() == 0) {
            last_time = current_time;
            return;
        }

        double dt = (current_time - last_time).seconds();
        last_time = current_time;

        // 🟢 PID terms
        integral += error * dt;
        double derivative = (error - prev_error) / dt;

        double output = Kp * error + Ki * integral + Kd * derivative;

        prev_error = error;

        std_msgs::msg::Float64 out;
        out.data = output;

        RCLCPP_INFO(this->get_logger(), "PID Output: %f", output);

        pub_->publish(out);
    }

    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr sub_;
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr pub_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PIDNode>());
    rclcpp::shutdown();
    return 0;
}
