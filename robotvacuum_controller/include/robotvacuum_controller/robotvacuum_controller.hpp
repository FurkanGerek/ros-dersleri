#ifndef ROBOTVACUUM_CONTROLLER__ROBOTVACUUM_CONTROLLER_HPP_
#define ROBOTVACUUM_CONTROLLER__ROBOTVACUUM_CONTROLLER_HPP_

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/state.hpp"

#include "rclcpp/node_interfaces/node_parameters_interface.hpp"
#include "robotvacuum_controller/robotvacuum_controller_parameters.hpp"

#include "controller_interface/controller_interface.hpp"
#include "hardware_interface/types/hardware_interface_type_values.hpp"

#include "geometry_msgs/msg/twist.hpp"

namespace robotvacuum_controller
{
    class RobotVacuumController : public controller_interface::ControllerInterface
    {

    public:
        controller_interface::CallbackReturn on_init() override;
        controller_interface::InterfaceConfiguration command_interface_configuration() const override;
        controller_interface::InterfaceConfiguration state_interface_configuration() const override;
        controller_interface::CallbackReturn on_configure(const rclcpp_lifecycle::State &previous_state) override;
        controller_interface::CallbackReturn on_activate(const rclcpp_lifecycle::State &previous_state) override;
        controller_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State &previous_state) override;
        controller_interface::return_type update(const rclcpp::Time &time, const rclcpp::Duration &period) override;

    private:
        rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub_;
        void cmd_vel_callback(const geometry_msgs::msg::Twist::SharedPtr msg);
        double linear_command_;
        double angular_command_;

    protected:
        std::shared_ptr<ParamListener> param_listener_;
        Params params_;
    };
}

#endif