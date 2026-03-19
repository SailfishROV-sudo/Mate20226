from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([

        Node(
            package='software_mate_pkg',
            executable='imu_node',
            name='imu_node',
            output='screen'
        ),

        Node(
            package='software_mate_pkg',
            executable='ekf_node',
            name='ekf_node',
            output='screen'
        ),

        Node(
            package='software_mate_pkg',
            executable='pid_node',
            name='pid_node',
            output='screen'
        ),

        Node(
            package='software_mate_pkg',
            executable='comm_node',
            name='comm_node',
            output='screen'
        ),

    ])
