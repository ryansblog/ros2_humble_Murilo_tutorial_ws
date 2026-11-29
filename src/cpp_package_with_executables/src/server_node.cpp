#include <memory>
#include <random>
#include "rclcpp/rclcpp.hpp"
#include "cpp_package_with_interfaces/srv/what_is_the_point.hpp"

using cpp_package_with_interfaces::srv::WhatIsThePoint;


std::mt19937 generator(std::random_device{}());
std::uniform_real_distribution<double> distribution(0.0, 1.0);

double value = distribution(generator);  // In [0.0, 1.0)

class ServiceNode : public rclcpp::Node
{
public:
    ServiceNode() : Node("service_node")
    {
        service_ = create_service<WhatIsThePoint>(
            "service_example",
            [this](WhatIsThePoint::Request::SharedPtr request,
                       WhatIsThePoint::Response::SharedPtr response) {
                        RCLCPP_INFO(get_logger(), "Received an amazing quote with id=%d", request->quote.id);
                        response->point.x = distribution_(generator_);
            }
        );
    }

private:
    rclcpp::Service<WhatIsThePoint>::SharedPtr service_;
    std::mt19937 generator_{std::random_device{}()};
    std::uniform_real_distribution<double> distribution_{0.0, 1.0};
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ServiceNode>());
    rclcpp::shutdown();
    return 0;
}