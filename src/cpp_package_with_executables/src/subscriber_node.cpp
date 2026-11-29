#include <memory>
#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "cpp_package_with_interfaces/msg/amazing_quote.hpp"

using cpp_package_with_interfaces::msg::AmazingQuote;

class SubscriberNode : public rclcpp::Node
{
public:
    SubscriberNode() : Node("subscriber_node")
    {
        subscription_ = create_subscription<AmazingQuote>(
            "amazing_quote_topic",
            10,
            [this](const AmazingQuote& message) {
                RCLCPP_INFO(get_logger(), "Received amazing quote: id=%d, quote=%s",
                    message.id,
                    message.quote.c_str());
            }
        );
    }

private:
    rclcpp::Subscription<AmazingQuote>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SubscriberNode>());
    rclcpp::shutdown();
    return 0;
}