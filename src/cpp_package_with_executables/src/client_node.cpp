#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "cpp_package_with_interfaces/srv/what_is_the_point.hpp"

using cpp_package_with_interfaces::srv::WhatIsThePoint;

using namespace std::chrono_literals;

class PeriodicClient : public rclcpp::Node
{
public:
    using Client = rclcpp::Client<WhatIsThePoint>;

    PeriodicClient() : Node("periodic_client")
    {
        client_ = create_client<WhatIsThePoint>("service_example");

        timer_ = create_wall_timer(1s, [this]() {
            send_request();
        });
    }

private:
    void send_request()
    {
        if (!client_->service_is_ready()) {
            RCLCPP_INFO(get_logger(), "Waiting for service...");
            return;
        }

        auto request = std::make_shared<WhatIsThePoint::Request>();
        request->quote.id = count_--;
        request->quote.quote = "Quote from client.";

        client_->async_send_request(
            request,
            [this](Client::SharedFuture future) {
                const auto& response = future.get();
                const auto& point = response->point;
                RCLCPP_INFO(
                    get_logger(),
                    "Received response from server: Point(x=%f,y=%f,z=%f)",
                    point.x,
                    point.y,
                    point.z);
            });
    }

    Client::SharedPtr client_;
    rclcpp::TimerBase::SharedPtr timer_;
    int count_ = 0;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PeriodicClient>());
    rclcpp::shutdown();
    return 0;
}