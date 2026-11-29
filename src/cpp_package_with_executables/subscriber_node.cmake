# <start>Executable: subscriber_node</start>
set(LOCAL_BINARY_NAME subscriber_node)

add_executable(${LOCAL_BINARY_NAME}
        "src/subscriber_node.cpp"
)

# Set up dependencies
ament_target_dependencies(${LOCAL_BINARY_NAME}
        rclcpp
        cpp_package_with_interfaces
)

target_link_libraries(${LOCAL_BINARY_NAME})

target_include_directories(${LOCAL_BINARY_NAME} PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)

target_compile_features(${LOCAL_BINARY_NAME} PUBLIC
        "c_std_99"
        "cxx_std_17"
)

install(TARGETS ${LOCAL_BINARY_NAME} DESTINATION
        lib/${PROJECT_NAME})

unset(LOCAL_BINARY_NAME)

# <end>Executable: subscriber_node</end>