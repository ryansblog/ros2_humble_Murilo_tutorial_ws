#include <chrono>
#include <memory>
#include <sstream>
#include "rclcpp/rclcpp.hpp"
#include "cpp_package_with_interfaces/msg/amazing_quote.hpp"

using namespace std::chrono_literals;

class PublisherNode : public rclcpp::Node
{
public:
    PublisherNode() : Node("publisher_node"), count_{0}
    {
        publisher_ = create_publisher<cpp_package_with_interfaces::msg::AmazingQuote>("amazing_quote_topic", 1);

        timer_ = create_wall_timer(1s, [this]() {
            cpp_package_with_interfaces::msg::AmazingQuote message;
            message.id = count_++;
            message.quote = "This is an amazing quote";
            publisher_->publish(message);
            std::stringstream ss;
            ss << "Published: Quote(id=" << message.id << ", quote=" << message.quote;
            RCLCPP_INFO(get_logger(), "Published: %s", ss.str().c_str());
        });
    }

private:
    rclcpp::Publisher<cpp_package_with_interfaces::msg::AmazingQuote>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    int count_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PublisherNode>());
    rclcpp::shutdown();
    return 0;
}