cmake_minimum_required(VERSION 3.8)
project(software_mate_pkg)

# ======================
# Compiler options
# ======================
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ======================
# Find dependencies
# ======================
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)

# ======================
# Nodes executables
# ======================
add_executable(imu_node src/imu_node.cpp)
add_executable(ekf_node src/ekf_node.cpp)
add_executable(pid_node src/pid_node.cpp)
add_executable(comm_node src/comm_node.cpp)
add_executable(stm_node src/stm_node.cpp)

# ======================
# Dependencies linking
# ======================
ament_target_dependencies(imu_node rclcpp sensor_msgs)
ament_target_dependencies(ekf_node rclcpp sensor_msgs)
ament_target_dependencies(pid_node rclcpp sensor_msgs std_msgs)
ament_target_dependencies(comm_node rclcpp std_msgs)
ament_target_dependencies(stm_node rclcpp)

# ======================
# Install executables
# ======================
install(TARGETS
  imu_node
  ekf_node
  pid_node
  comm_node
  stm_node
  DESTINATION lib/${PROJECT_NAME}
)

# ======================
# Install launch files
# ======================
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

# ======================
# Testing (optional)
# ======================
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

# ======================
# IMPORTANT: always last
# ======================
ament_package()
