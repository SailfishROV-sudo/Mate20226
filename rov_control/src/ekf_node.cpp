#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/imu.hpp"
#include "std_msgs/msg/float64.hpp"
#include <cmath>

class EKFNode : public rclcpp::Node {
public:
    EKFNode() : Node("ekf_node") {

        sub_ = create_subscription<sensor_msgs::msg::Imu>(
            "/imu/data", 10,
            std::bind(&EKFNode::callback, this, std::placeholders::_1));

        pub_ = create_publisher<std_msgs::msg::Float64>("/angle", 10);

        angle = 0.0;
        K = 0.98; 
    }

private:
    double angle;
    double K;
    rclcpp::Time last_time;

    void callback(sensor_msgs::msg::Imu::SharedPtr msg) {

        auto current_time = now();

        
        if (last_time.nanoseconds() == 0) {
            last_time = current_time;
            return;
        }

        double dt = (current_time - last_time).seconds();
        last_time = current_time;

        // 🟢 Prediction (Gyro)
        double gyro = msg->angular_velocity.z;
        angle += gyro * dt;

        // 🟢 Update (Accelerometer)
        double acc_angle = atan2(
            msg->linear_acceleration.x,
            msg->linear_acceleration.z);

        angle = K * angle + (1 - K) * acc_angle;

        std_msgs::msg::Float64 out;
        out.data = angle;

        RCLCPP_INFO(this->get_logger(), "Angle: %f", angle);

        pub_->publish(out);
    }

    rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr sub_;
    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr pub_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<EKFNode>());
    rclcpp::shutdown();
    return 0;
}
