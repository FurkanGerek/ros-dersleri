#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "std_msgs/msg/float64_multi_array.hpp"

using namespace std::chrono_literals;

class DiffDrivePublisher : public rclcpp::Node
{
public:
    DiffDrivePublisher()
        : Node("diff_drive_publisher")
    {
        publisher_ = this->create_publisher<std_msgs::msg::Float64MultiArray>("/simple_velocity_controller/commands", 10);
        subscription_ = this->create_subscription<geometry_msgs::msg::Twist>(
            "/cmd_vel", 10, std::bind(&DiffDrivePublisher::cmd_vel_callback, this, std::placeholders::_1));

        wheel_separation_ = 0.3;
        radius_ = 0.04;
    }

private:
    void cmd_vel_callback(const geometry_msgs::msg::Twist &msg) const
    {
        double linear_command = msg.linear.x;
        double angular_command = msg.angular.z;

        double velocity_left = (linear_command - angular_command * wheel_separation_ / 2.0) / radius_;
        double velocity_right = (linear_command + angular_command * wheel_separation_ / 2.0) / radius_;

        auto message = std_msgs::msg::Float64MultiArray();
        message.data = {velocity_left, velocity_right};
        publisher_->publish(message);
    }

    rclcpp::Publisher<std_msgs::msg::Float64MultiArray>::SharedPtr publisher_;
    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr subscription_;

    double wheel_separation_, radius_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DiffDrivePublisher>());
    rclcpp::shutdown();
    return 0;
}