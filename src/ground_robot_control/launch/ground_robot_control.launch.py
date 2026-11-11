from launch import LaunchDescription
import launch_ros.actions
import math

from launch.actions import ExecuteProcess, SetEnvironmentVariable
from launch.substitutions import PathJoinSubstitution
from launch_ros.substitutions import FindPackageShare

def generate_launch_description():

    world_path = PathJoinSubstitution([
        FindPackageShare("ground_robot_control"),
        "worlds",
        "sensor_tutorial.sdf",
    ])

    return LaunchDescription([
        SetEnvironmentVariable("GZ_PARTITION","hakki_lidar_demo"),
        #launch_ros.actions.Node(
        #   package='ground_robot_control',
        #    executable='velocity_publisher', output='screen',parameters=[{"forward_speed" : 2.0, "turn_speed" : 0.0}]),
        launch_ros.actions.Node(
            package="ros_gz_bridge",
            executable="parameter_bridge",
            arguments=["/cmd_vel@geometry_msgs/msg/Twist]gz.msgs.Twist"],
            output="screen",
        ),
        ExecuteProcess(
            cmd=['gz','sim','-r',world_path],
            output='screen'
        ),

    ])