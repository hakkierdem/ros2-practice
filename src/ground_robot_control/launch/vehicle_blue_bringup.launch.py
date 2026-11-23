from launch import LaunchDescription
import launch_ros.actions
import math

from launch.actions import ExecuteProcess, SetEnvironmentVariable, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import PathJoinSubstitution
from launch_ros.substitutions import FindPackageShare

def generate_launch_description():

    robot_launch_path = PathJoinSubstitution([
        FindPackageShare('ground_robot_control'),
        'launch',
        'ground_robot_control.launch.py',
    ])

    robot_bringup = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(robot_launch_path)
    )

    map_path = PathJoinSubstitution([
        FindPackageShare("ground_robot_control"),
        "maps",
        "vehicle_blue_map_v2.yaml",
    ])

    config_path = PathJoinSubstitution([
        FindPackageShare("ground_robot_control"),
        "config",
        "nav2_params.yaml",
    ])

    localization_path = PathJoinSubstitution([
        FindPackageShare("nav2_bringup"),
        "launch",
        "localization_launch.py"
    ])

    localization_bringup = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(localization_path),
        launch_arguments={
            'use_sim_time': 'true',
            'map': map_path,
            'params_file': config_path,
        }.items()
    )

    navigation_path = PathJoinSubstitution([
        FindPackageShare("nav2_bringup"),
        "launch",
        "navigation_launch.py",
    ])

    navigation_bringup = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(navigation_path),
        launch_arguments={
            'use_sim_time': 'true',
            'params_file': config_path,
            'autostart': 'true',
        }.items()
    )

    rviz2_config_path = PathJoinSubstitution([
        FindPackageShare("ground_robot_control"),
        "config",
        "vehicle_blue.rviz",
    ])

    rviz2_bringup = launch_ros.actions.Node(
        package="rviz2",
        executable="rviz2",
        parameters=[
            {"use_sim_time": True}
        ],
        arguments=["-d", rviz2_config_path],
    )

    return LaunchDescription([
        robot_bringup,
        localization_bringup,
        navigation_bringup,
        rviz2_bringup,
    ])