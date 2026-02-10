#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float64.hpp>

class SensorSim : public rclcpp::Node
{
public:
  SensorSim() : Node("sensor_sim"), position_(0.0), velocity_(0.0)
  {
    // ===== 5C: COMMUNICATION =====
    // ============================================
    // TODO: Create subscriber for control input
    // ============================================
    // Hint: Use create_subscription<std_msgs::msg::Float64>()
    // Topic name: "control"
    // Queue size: 10
    // Callback: Lambda function that updates velocity and position
    //   - velocity_ += msg->data * 0.01;
    //   - velocity_ *= 0.9;  // Damping
    //   - position_ += velocity_ * 0.01;
    
    // TODO: Subscribe to control output(Lambda function)
    // control_sub_ = create_subscription<MESSAGE_TYPE>(
    //   <topic_name>, <queue_size>,
    //   [this](const MESSAGE_TYPE::SharedPtr msg) {
    //     // Simple physics: control affects velocity
    //     velocity_ += msg->data * 0.01;
    //     velocity_ *= 0.9;  // Damping
    //     position_ += velocity_ * 0.01;
    //   });
    
    // ============================================
    // TODO: Create publisher for position
    // ============================================
    // Hint: Use create_publisher<std_msgs::msg::Float64>()
    // Topic name: "position"
    // Queue size: 10
    
    // TODO: Publish position
    // position_pub_ = create_publisher<MESSAGE_TYPE>(<topic_name>, <queue_size>);
    
    // ===== 5C: COORDINATION =====
    // Update at 100 Hz
    timer_ = create_wall_timer(
      std::chrono::milliseconds(10),
      [this]() {
        auto msg = std_msgs::msg::Float64();
        msg.data = position_;
        position_pub_->publish(msg);
      });
    
    RCLCPP_INFO(get_logger(), "Sensor Simulator started");
  }

private:
  rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr control_sub_;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr position_pub_;
  rclcpp::TimerBase::SharedPtr timer_;
  double position_;
  double velocity_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SensorSim>());
  rclcpp::shutdown();
  return 0;
}
