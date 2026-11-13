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
            arguments=["/cmd_vel@geometry_msgs/msg/Twist]gz.msgs.Twist",
                       "/lidar@sensor_msgs/msg/LaserScan[gz.msgs.LaserScan",
                       "/model/vehicle_blue/odometry@nav_msgs/msg/Odometry[gz.msgs.Odometry",
                       "/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock",
                       "/model/vehicle_blue/tf@tf2_msgs/msg/TFMessage[gz.msgs.Pose_V"],
            remappings=[("/model/vehicle_blue/tf","/tf")],
            output="screen",
        ),
        launch_ros.actions.Node(
            package="tf2_ros",
            executable="static_transform_publisher",
            arguments=[
                "--x", "0.8",
                "--y", "0.0",
                "--z", "0.5",
                "--frame-id", "vehicle_blue/chassis",
                "--child-frame-id", "vehicle_blue/chassis/gpu_lidar",
            ]
        ),
        ExecuteProcess(
            cmd=['gz','sim','-r',world_path],
            output='screen'
        ),

    ])