#include <chrono>
#include <functional>
#include <memory>
#include <string>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "global_messages/msg/controller.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

class JoyPublisher : public rclcpp::Node
{
  public:
    JoyPublisher()
    : Node("joystick_publisher")
    {
      sub_ = this->create_subscription<sensor_msgs::msg::Joy>(
    "/joy", 10,
    std::bind(&JoyPublisher::joyCallback, this, std::placeholders::_1));
    pub_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
    }

  private:

    void joyCallback(const sensor_msgs::msg::Joy::SharedPtr msg)
    {
      bool flag = false;
      auto message = global_messages::msg::Controller();
      message.velx = msg->axes[0]*3;
      message.vely = msg->axes[1]*3;
      message.angvel = msg->axes[3]*3;
      RCLCPP_INFO(this->get_logger(), "Publishing: '%f'", message.velx);
        RCLCPP_INFO(this->get_logger(), "Publishing: '%f'", message.vely);
        RCLCPP_INFO(this->get_logger(), "Publishing: '%f'", message.angvel);
        auto twist_msg = geometry_msgs::msg::Twist();
        twist_msg.linear.x = message.vely;
        twist_msg.linear.y = message.velx;
        twist_msg.angular.z = message.angvel;
        pub_->publish(twist_msg);

        
    }

    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr sub_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_;
    
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<JoyPublisher>());
  rclcpp::shutdown();
  return 0;
}