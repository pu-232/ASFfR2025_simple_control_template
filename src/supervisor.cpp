#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float64.hpp>
#include <vector>

class Supervisor : public rclcpp::Node
{
public:
  Supervisor() : Node("supervisor")
  {
    // ===== 5C: CONFIGURATION =====
    // ============================================
    // TODO: Declare and retrieve waypoints parameter
    // ============================================
    // Hint 1: Use declare_parameter("waypoints", default_vector)
    // Hint 2: Use get_parameter("waypoints").as_double_array()
    // Parameter name: "waypoints"
    // Type: vector of doubles
    // Example default: std::vector<double>{0.0, 5.0, 10.0, 5.0, 0.0}
    
    // TODO: Define mission waypoints as parameters
    // declare_parameter(<parameter_name>, std::vector<double>{<values>});
    // waypoints_ = get_parameter(<parameter_name>).as_double_array();
    current_step_ = 0;
    
    RCLCPP_INFO(get_logger(), "Mission configured with %zu waypoints", waypoints_.size());
    
    // ===== 5C: COMMUNICATION =====
    // ============================================
    // TODO: Create publisher for target position
    // ============================================
    // Hint: Use create_publisher<std_msgs::msg::Float64>()
    // Topic name: "target"
    // Queue size: 10
    
    // TODO: Publish target positions to loop controller
    // target_pub_ = create_publisher<MESSAGE_TYPE>(<topic_name>, <queue_size>);
    
    // ============================================
    // TODO: Create subscriber for current position
    // ============================================
    // Hint: Use create_subscription<std_msgs::msg::Float64>()
    // Topic name: "position"
    // Queue size: 10
    // Callback: Lambda function that sets current_position_ = msg->data
    
    // TODO: Subscribe to current position for monitoring
    // position_sub_ = create_subscription<MESSAGE_TYPE>(
    //   <topic_name>, <queue_size>,
    //   [this](const MESSAGE_TYPE::SharedPtr msg) {
    //     current_position_ = msg->data;
    //   });
    
    // ===== 5C: COORDINATION =====
    // Send new target every 2 seconds (slow deliberate planning)
    timer_ = create_wall_timer(
      std::chrono::seconds(2),
      [this]() { execute_mission_step(); });
    
    RCLCPP_INFO(get_logger(), "Supervisor started at 0.5 Hz");
  }

private:
  // ===== 5C: COMPUTATION =====
  // High-level decision making and mission execution
  void execute_mission_step()
  {
    if (current_step_ >= waypoints_.size()) {
      RCLCPP_INFO(get_logger(), "Mission complete! Final position: %.2f", current_position_);
      timer_->cancel();  // Stop mission
      return;
    }
    
    // Get next waypoint
    double target = waypoints_[current_step_];
    
    // Publish target
    auto msg = std_msgs::msg::Float64();
    msg.data = target;
    target_pub_->publish(msg);
    
    RCLCPP_INFO(get_logger(), "Mission step %zu/%zu: Target = %.1f (current pos: %.2f)", 
                current_step_ + 1, waypoints_.size(), target, current_position_);
    
    current_step_++;
  }
  
  // Communication interfaces
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr target_pub_;
  rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr position_sub_;
  
  // Coordination (timing)
  rclcpp::TimerBase::SharedPtr timer_;
  
  // Configuration (mission parameters)
  std::vector<double> waypoints_;
  
  // Computation (mission state)
  size_t current_step_;
  double current_position_ = 0.0;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Supervisor>());
  rclcpp::shutdown();
  return 0;
}
