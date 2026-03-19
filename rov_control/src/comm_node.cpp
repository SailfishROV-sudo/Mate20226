#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float64.hpp"
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <cstring>

class CommNode : public rclcpp::Node {
public:
    CommNode() : Node("comm_node") {

        sub_ = create_subscription<std_msgs::msg::Float64>(
            "/control", 10,
            std::bind(&CommNode::callback, this, std::placeholders::_1));

        // 🟢 افتح UART
        serial_port = open("/dev/ttyUSB0", O_RDWR);

        if (serial_port < 0) {
            RCLCPP_ERROR(this->get_logger(), "Failed to open serial port");
            return;
        }

        struct termios tty;
        memset(&tty, 0, sizeof tty);

        if (tcgetattr(serial_port, &tty) != 0) {
            RCLCPP_ERROR(this->get_logger(), "Error from tcgetattr");
            return;
        }

        cfsetispeed(&tty, B115200);
        cfsetospeed(&tty, B115200);

        tty.c_cflag |= (CLOCAL | CREAD);
        tty.c_cflag &= ~CSIZE;
        tty.c_cflag |= CS8;
        tty.c_cflag &= ~PARENB;
        tty.c_cflag &= ~CSTOPB;

        tcsetattr(serial_port, TCSANOW, &tty);

        RCLCPP_INFO(this->get_logger(), "Serial Port Opened");
    }

private:
    int serial_port;

    void callback(std_msgs::msg::Float64::SharedPtr msg) {

        double value = msg->data;

        std::string data = std::to_string(value) + "\n";

        write(serial_port, data.c_str(), data.size());

        RCLCPP_INFO(this->get_logger(), "Sent: %s", data.c_str());
    }

    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr sub_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<CommNode>());
    rclcpp::shutdown();
    return 0;
}
