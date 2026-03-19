#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/imu.hpp"
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define MPU_ADDR 0x68

class ImuNode : public rclcpp::Node {
public:
    ImuNode() : Node("imu_node") {

        pub_ = create_publisher<sensor_msgs::msg::Imu>("/imu/data", 10);

        file = open("/dev/i2c-1", O_RDWR);

        if (file < 0) {
            RCLCPP_ERROR(this->get_logger(), "Failed to open I2C device");
            return;
        }

        if (ioctl(file, I2C_SLAVE, MPU_ADDR) < 0) {
            RCLCPP_ERROR(this->get_logger(), "Failed to connect to IMU");
            return;
        }

        write_reg(0x6B, 0); // wake up MPU6050

        timer_ = create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&ImuNode::read_imu, this));
    }

private:
    int file;

    void write_reg(int reg, int value) {
        char buf[2] = { (char)reg, (char)value };
        write(file, buf, 2);
    }

    int16_t read_word(int reg) {
        char reg_buf = reg;
        write(file, &reg_buf, 1);
        char data[2];
        read(file, data, 2);
        return (data[0] << 8) | data[1];
    }

    void read_imu() {

        auto msg = sensor_msgs::msg::Imu();

        int16_t gyro_z = read_word(0x47);

        msg.angular_velocity.z = gyro_z / 131.0;

        RCLCPP_INFO(this->get_logger(), "Gyro Z: %f", msg.angular_velocity.z);

        pub_->publish(msg);
    }

    rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ImuNode>());
    rclcpp::shutdown();
    return 0;
}
