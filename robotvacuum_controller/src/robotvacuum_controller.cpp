#include "robotvacuum_controller/robotvacuum_controller.hpp"

namespace robotvacuum_controller
{
    constexpr auto DEFAULT_CMD_VEL_TOPIC = "~/cmd_vel";

    using hardware_interface::HW_IF_VELOCITY;

    controller_interface::CallbackReturn RobotVacuumController::on_init()
    {
        RCLCPP_INFO(get_node()->get_logger(), "on_init() fonksiyonu basladi.");

        try
        {
            param_listener_ = std::make_shared<ParamListener>(get_node());
            params_ = param_listener_->get_params();
        }
        catch (const std::exception &e)
        {
            fprintf(stderr, "Exception thrown during init stage with message: %s \n", e.what());
            return controller_interface::CallbackReturn::ERROR;
        }

        return controller_interface::CallbackReturn::SUCCESS;
    }

    controller_interface::InterfaceConfiguration RobotVacuumController::command_interface_configuration() const
    {
        RCLCPP_INFO(get_node()->get_logger(), "Komut arayüzü konfigüre edildi.");
        std::vector<std::string> conf_names;

        conf_names.push_back(params_.left_wheel_joint + "/" + HW_IF_VELOCITY);
        conf_names.push_back(params_.right_wheel_joint + "/" + HW_IF_VELOCITY);

        return {controller_interface::interface_configuration_type::INDIVIDUAL, conf_names};
    }

    controller_interface::InterfaceConfiguration RobotVacuumController::state_interface_configuration() const
    {
        RCLCPP_INFO(get_node()->get_logger(), "Durum arayüzü konfigüre edildi.");

        std::vector<std::string> conf_names;

        conf_names.push_back(params_.left_wheel_joint + "/" + HW_IF_VELOCITY);
        conf_names.push_back(params_.right_wheel_joint + "/" + HW_IF_VELOCITY);

        return {controller_interface::interface_configuration_type::INDIVIDUAL, conf_names};
    }

    controller_interface::CallbackReturn RobotVacuumController::on_configure(const rclcpp_lifecycle::State &)
    {
        cmd_vel_sub_ = get_node()->create_subscription<geometry_msgs::msg::Twist>(DEFAULT_CMD_VEL_TOPIC, rclcpp::SystemDefaultsQoS(), std::bind(&RobotVacuumController::cmd_vel_callback, this, std::placeholders::_1));

        return CallbackReturn::SUCCESS;
    }

    controller_interface::CallbackReturn RobotVacuumController::on_activate(const rclcpp_lifecycle::State &)
    {
        return CallbackReturn::SUCCESS;
    }

    controller_interface::CallbackReturn RobotVacuumController::on_deactivate(const rclcpp_lifecycle::State &)
    {
        linear_command_ = 0.0;
        angular_command_ = 0.0;
        return CallbackReturn::SUCCESS;
    }

    controller_interface::return_type RobotVacuumController::update(const rclcpp::Time &time, const rclcpp::Duration &period)
    {
        (void)time;
        (void)period;

        double velocity_left = (linear_command_ - angular_command_ * params_.wheel_separation / 2.0) / params_.radius;
        double velocity_right = (linear_command_ + angular_command_ * params_.wheel_separation / 2.0) / params_.radius;

        command_interfaces_[0].set_value(velocity_left);
        command_interfaces_[1].set_value(velocity_right);

        return controller_interface::return_type::OK;
    }

    void RobotVacuumController::cmd_vel_callback(const geometry_msgs::msg::Twist::SharedPtr msg)
    {
        linear_command_ = msg->linear.x;
        angular_command_ = msg->angular.z;
    }
}
#include "pluginlib/class_list_macros.hpp"

PLUGINLIB_EXPORT_CLASS(robotvacuum_controller::RobotVacuumController, controller_interface::ControllerInterface)
