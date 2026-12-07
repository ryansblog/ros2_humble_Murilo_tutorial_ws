from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            output='screen',
            emulate_tty=True,
            package='cpp_package_with_executables',
            executable='server_node',
            name='demo_server_node',
            parameters=[]
        ),

        Node(
            output='screen',
            emulate_tty=True,
            package='cpp_package_with_executables',
            executable='client_node',
            name='demo_client_node',
            parameters=[]
        ),
    ])