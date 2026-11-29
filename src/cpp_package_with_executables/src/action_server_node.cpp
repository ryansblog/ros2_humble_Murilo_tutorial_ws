#include <cmath>
#include <memory>
#include <thread>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "cpp_package_with_interfaces/action/move_straight_in2_d.hpp"

using cpp_package_with_interfaces::action::MoveStraightIn2D;

class MoveToServer : public rclcpp::Node {
public:
    using GoalHandle = rclcpp_action::ServerGoalHandle<MoveStraightIn2D>;

    MoveToServer() : Node("move_to_server") {
        server_ = rclcpp_action::create_server<MoveStraightIn2D>(
            this,
            "move_to_action",

            // Goal handler
            [](const rclcpp_action::GoalUUID & uuid,
               std::shared_ptr<const MoveStraightIn2D::Goal> goal) {
                return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
            },

            // Cancel handler
            [](std::shared_ptr<GoalHandle> handle) {
                return rclcpp_action::CancelResponse::ACCEPT;
            },

            // Accepted handler
            [this](std::shared_ptr<GoalHandle> handle) {
                std::thread([this, handle]() {
                    execute(handle);
                }).detach();
            }
        );
    }

private:
    rclcpp_action::Server<MoveStraightIn2D>::SharedPtr server_;

    void execute(std::shared_ptr<GoalHandle> handle) {
        // Get the actual goal in the original request
        auto goal = handle->get_goal();
        // Prepare a feedback instance here.
        auto feedback = std::make_shared<MoveStraightIn2D::Feedback>();
        // Prepare a result instance here.
        auto result = std::make_shared<MoveStraightIn2D::Result>();

        auto target = goal->desired_position;
        geometry_msgs::msg::Point position;

        rclcpp::Rate rate(2);

        while (rclcpp::ok()) {
            // Handle cancellation
            if (handle->is_canceling()) {
                result->final_position = position;
                handle->canceled(result);
                return;
            }

            double dx = target.x - position.x;
            double dy = target.y - position.y;
            double dz = target.z - position.z;

            double distance = std::sqrt(
                dx * dx + dy * dy + dz * dz
            );

            // Check whether the destination is reached
            if (distance <= 0.1) {
                result->final_position = position;
                handle->succeed(result);
                return;
            }

            // Simulate movement toward the target
            position.x += dx * 0.2;
            position.y += dy * 0.2;
            position.z += dz * 0.2;

            feedback->distance = distance * 0.8;
            handle->publish_feedback(feedback);
            rate.sleep();
        }
    }
};

int main(int argc, char ** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<MoveToServer>());
    rclcpp::shutdown();
    return 0;
}