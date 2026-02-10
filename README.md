# Simple ROS2 Layered Control System - Student Template

A tutorial implementation demonstrating:
- **5C Design Principles** (Computation, Configuration, Coordination, Communication, Composition)
- **Layered Architecture** (Fast FRT and Slow SRT layers)
- **Component-Based Software Development** in ROS2

## Tasks

You need to complete the following:

### 1. Communication (Topic Publishers/Subscribers)
- [ ] In `loop_controller.cpp`: Create subscribers for target and position topics
- [ ] In `loop_controller.cpp`: Create publisher for control topic
- [ ] In `sensor_sim.cpp`: Create subscriber for control topic
- [ ] In `sensor_sim.cpp`: Create publisher for position topic
- [ ] In `supervisor.cpp`: Create publisher for target topic
- [ ] In `supervisor.cpp`: Create subscriber for position topic

### 2. Configuration (Parameters)
- [ ] In `loop_controller.cpp`: Declare and retrieve PID parameters (kp, ki, kd)
- [ ] In `supervisor.cpp`: Declare and retrieve waypoints parameter
- [ ] In `config/control_params.yaml`: Set appropriate parameter values
- [ ] In `launch/system.launch.py`: Load configuration file for nodes

## Architecture

```
┌─────────────────────────┐
│   Supervisor (0.5 Hz)   │  High-level planning
└────────┬────────────────┘
         │ /target
┌────────▼────────────────┐
│ Loop Controller (100Hz) │  PID control
└────────┬────────────────┘
         │ /control
┌────────▼────────────────┐
│   Sensor Simulator      │  Plant model
└─────────────────────────┘
```

## Build

```bash
cd ~/TA_ws
colcon build --packages-select simple_control_template
source install/setup.bash
```

## Run

### Launch all nodes:
```bash
ros2 launch simple_control_template system.launch.py
```

### Or run individual nodes (for testing):
```bash
# Terminal 1
ros2 run simple_control_template sensor_sim

# Terminal 2
ros2 run simple_control_template loop_controller --ros-args --params-file install/simple_control_template/share/simple_control_template/config/control_params.yaml

# Terminal 3
ros2 run simple_control_template supervisor --ros-args --params-file install/simple_control_template/share/simple_control_template/config/control_params.yaml
```

## Monitor

```bash
# View topics
ros2 topic list

# Monitor position
ros2 topic echo /position

# View node graph
rqt_graph

# Plot data
ros2 run rqt_plot rqt_plot /position/data /target/data
```

## Testing Your Implementation

1. **Topic Communication**: Use `ros2 topic list` to verify all topics exist
2. **Message Flow**: Use `rqt_graph` to visualize connections
3. **Data Flow**: Use `ros2 topic echo /position` to see sensor data
4. **Parameters**: Use `ros2 param list /loop_controller` to check parameters
5. **System Behavior**: The system should move through waypoints smoothly



