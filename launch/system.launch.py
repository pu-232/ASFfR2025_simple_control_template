from launch import LaunchDescription
from launch_ros.actions import Node
import os
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    # 5C: CONFIGURATION - Load parameter file
    config = os.path.join(
        get_package_share_directory('simple_control_template'),
        'config',
        'control_params.yaml'
    )
    
    # 5C: COMPOSITION - Define all nodes and how they connect
    return LaunchDescription([
        # Sensor simulator
        Node(
            package='simple_control_template',
            executable='sensor_sim',
            name='sensor_sim',
            output='screen'
        ),
        
        # Loop Controller (FRT layer - 100 Hz)
        Node(
            package='simple_control_template',
            executable='loop_controller',
            name='loop_controller',
            parameters=[config],  # 5C: CONFIGURATION
            output='screen'
        ),
        
        # Supervisor (SRT layer - 0.5 Hz)
        Node(
            package='simple_control_template',
            executable='supervisor',
            name='supervisor',
            parameters=[config],  # 5C: CONFIGURATION
            output='screen'
        ),
    ])
