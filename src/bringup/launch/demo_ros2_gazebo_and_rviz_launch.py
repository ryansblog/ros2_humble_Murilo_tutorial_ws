import os
from launch import LaunchDescription
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from launch.actions import IncludeLaunchDescription, DeclareLaunchArgument
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory

from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration, AndSubstitution, EqualsSubstitution, NotEqualsSubstitution, PathJoinSubstitution

def generate_launch_description():
    rviz_arg = DeclareLaunchArgument("rviz", default_value="false")
    rviz_config_arg = DeclareLaunchArgument("rviz_config", default_value="")
    # An alternative approach is to use OpaqueFunction
    rviz_node = [
        Node(
            package="rviz2",
            executable="rviz2",
            condition=IfCondition(
                AndSubstitution(
                    LaunchConfiguration("rviz"),
                    EqualsSubstitution(LaunchConfiguration("rviz_config"), "")
                )),
            arguments=[]
        ),
        Node(
            package="rviz2",
            executable="rviz2",
            condition=IfCondition(
                AndSubstitution(
                    LaunchConfiguration("rviz"),
                    NotEqualsSubstitution(LaunchConfiguration("rviz_config"), "")
                )),
            arguments=["-d", PathJoinSubstitution([
                FindPackageShare("bringup"),
                "config",
                LaunchConfiguration("rviz_config")
            ])]
        ),
    ]

    return LaunchDescription([
        rviz_arg,
        rviz_config_arg,
        *rviz_node,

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
        ),
    ])