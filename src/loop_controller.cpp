#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float64.hpp>

class LoopController : public rclcpp::Node
{
public:
  LoopController() : Node("loop_controller")
  {
    // ===== 5C: CONFIGURATION =====
    // ============================================
    // TODO: Declare and retrieve PID parameters
    // ============================================
    // Hint 1: Use declare_parameter("name", default_value)
    // Hint 2: Use get_parameter("name").as_double()
    // Required parameters: kp, ki, kd (all doubles)
    
    // TODO: Declare parameters with default values
    // declare_parameter(<parameter_name>, <default_value>);
    // ... repeat for ki and kd
    
    // TODO: Retrieve parameter values
    // kp_ = get_parameter(<parameter_name>).as_double();
    // ... repeat for ki and kd
    
    RCLCPP_INFO(get_logger(), "PID gains: Kp=%.2f, Ki=%.2f, Kd=%.2f", kp_, ki_, kd_);
    
    // ===== 5C: COMMUNICATION =====
    // ============================================
    // TODO: Create subscriber for target position
    // ============================================
    // Hint: Use create_subscription<std_msgs::msg::Float64>()
    // Topic name: "target"
    // Queue size: 10
    // Callback: Lambda function that sets target_ = msg->data
    
    // TODO: Subscribe to target position from supervisor
    // target_sub_ = create_subscription<MESSAGE_TYPE>(
    //   <topic_name>, <queue_size>,
    //   [this](const MESSAGE_TYPE::SharedPtr msg) {
    //     target_ = msg->data;
    //   });
    
    // ============================================
    // TODO: Create subscriber for current position
    // ============================================
    // Hint: Similar to target subscriber above
    // Topic name: "position"
    // Queue size: 10
    // Callback: Lambda function that sets position_ = msg->data
    
    // TODO: Subscribe to current position from sensor
    // sensor_sub_ = create_subscription<MESSAGE_TYPE>(
    //   <topic_name>, <queue_size>,
    //   [this](const MESSAGE_TYPE::SharedPtr msg) {
    //     position_ = msg->data;
    //   });
    
    // ============================================
    // TODO: Create publisher for control output
    // ============================================
    // Hint: Use create_publisher<std_msgs::msg::Float64>()
    // Topic name: "control"
    // Queue size: 10
    
    // TODO: Publish control output
    // control_pub_ = create_publisher<MESSAGE_TYPE>(<topic_name>, <queue_size>);
    
    // ===== 5C: COORDINATION =====
    // Run control loop at 100 Hz (10 ms) - this is the timing control
    timer_ = create_wall_timer(
      std::chrono::milliseconds(10),
      [this]() { control_loop(); });
    
    RCLCPP_INFO(get_logger(), "Loop Controller started at 100 Hz");
  }

private:
  // ===== 5C: COMPUTATION =====
  // The actual control algorithm (PID)
  void control_loop()
  {
    double error = target_ - position_;
    
    // Proportional term
    double p_term = kp_ * error;
    
    // Integral term
    integral_ += error * 0.01;  // dt = 0.01 s
    double i_term = ki_ * integral_;
    
    // Derivative term
    double derivative = (error - prev_error_) / 0.01;
    double d_term = kd_ * derivative;
    
    prev_error_ = error;
    
    // Control output
    double control = p_term + i_term + d_term;
    
    // Publish control signal
    auto msg = std_msgs::msg::Float64();
    msg.data = control;
    control_pub_->publish(msg);
  }
  
  // Communication interfaces
  rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr target_sub_;
  rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr sensor_sub_;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr control_pub_;
  
  // Coordination (timing)
  rclcpp::TimerBase::SharedPtr timer_;
  
  // Configuration (parameters)
  double kp_, ki_, kd_;
  
  // Computation (state variables)
  double target_ = 0.0;
  double position_ = 0.0;
  double integral_ = 0.0;
  double prev_error_ = 0.0;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<LoopController>());
  rclcpp::shutdown();
  return 0;
}
