#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "cpp_package_with_interfaces/action/move_straight_in2_d.hpp"

using cpp_package_with_interfaces::action::MoveStraightIn2D;

class MoveToClient : public rclcpp::Node {
public:
    using GoalHandle = rclcpp_action::ClientGoalHandle<MoveStraightIn2D>;

    MoveToClient() : Node("move_to_client") {
        client_ = rclcpp_action::create_client<MoveStraightIn2D>(
            this, "move_to_action"
        );
    }

    void send_goal() {
        client_->wait_for_action_server();

        MoveStraightIn2D::Goal goal;
        goal.desired_position.x = 10.0;
        goal.desired_position.y = 5.0;
        goal.desired_position.z = 0.0;

        auto options = rclcpp_action::Client<MoveStraightIn2D>::SendGoalOptions();

        // Goal response callback
        options.goal_response_callback = [this](GoalHandle::SharedPtr handle)
        {
            if (handle) {
                RCLCPP_INFO(get_logger(), "Gaol accepted.");
            } else {
                RCLCPP_INFO(get_logger(), "Gaol rejected.");
            }
        };

        // Feedback callback
        options.feedback_callback = [this](
                [[maybe_unused]] GoalHandle::SharedPtr handle,
                std::shared_ptr<const MoveStraightIn2D::Feedback> feedback)
        {
            RCLCPP_INFO(get_logger(), "Distance: %f", feedback->distance);
        };

        // Result callback
        options.result_callback = [this](const GoalHandle::WrappedResult & response)
        {
            auto position = response.result->final_position;
            if (response.code ==
                rclcpp_action::ResultCode::SUCCEEDED) {
                RCLCPP_INFO(get_logger(), "Goal is reached. Final position: (%f, %f, %f)",
                    position.x,
                    position.y,
                    position.z
                );
            } else {
                RCLCPP_WARN(get_logger(), "Goal did not succeed. Final position: (%f, %f, %f)",
                    position.x,
                    position.y,
                    position.z
                );
            }
        };
        client_->async_send_goal(goal, options);
    }

private:
    rclcpp_action::Client<MoveStraightIn2D>::SharedPtr client_;
};

int main(int argc, char ** argv) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<MoveToClient>();
    node->send_goal();
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}