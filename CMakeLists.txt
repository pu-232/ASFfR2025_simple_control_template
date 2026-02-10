cmake_minimum_required(VERSION 3.8)
project(simple_control_template)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

# Loop Controller
add_executable(loop_controller src/loop_controller.cpp)
ament_target_dependencies(loop_controller rclcpp std_msgs)

# Supervisor
add_executable(supervisor src/supervisor.cpp)
ament_target_dependencies(supervisor rclcpp std_msgs)

# Sensor Simulator
add_executable(sensor_sim src/sensor_sim.cpp)
ament_target_dependencies(sensor_sim rclcpp std_msgs)

# Install executables
install(TARGETS
  loop_controller
  supervisor
  sensor_sim
  DESTINATION lib/${PROJECT_NAME}
)

# Install launch files and config
install(DIRECTORY
  launch
  config
  DESTINATION share/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
