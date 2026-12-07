import os
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory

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

        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                os.path.join(
                    get_package_share_directory("ros_gz_sim"),
                    "launch",
                    "gz_sim.launch.py")),

            launch_arguments={
                "gz_args": "-r shapes.sdf",
            }.items(),
        )
    ])