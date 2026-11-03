from launch import LaunchDescription
import launch_ros.actions
import math

def generate_launch_description():
    return LaunchDescription([
        launch_ros.actions.Node(
            package='target_pipeline',
            executable='target_publisher_node', output='screen'),
        launch_ros.actions.Node(
            package='target_pipeline',
            executable='target_subscriber_node', parameters=[{"expected_frame_id" : "map", "max_age_seconds" : 2.0}], output='screen'),
        launch_ros.actions.Node(
            package='tf2_ros',
            executable='static_transform_publisher',
            arguments=[
                '--frame-id', 'map',
                '--child-frame-id', 'observer',
                '--x', '4',
                '--y', '2',
                '--z', '0',
                '--yaw', str(math.pi / 2),
            ]
        )
    ])