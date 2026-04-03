cmake_minimum_required(VERSION 3.8)
project(vive_mujoco_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(glfw3 REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)

add_executable(vive_mujoco_viewer src/vive_mujoco_viewer.cpp)

ament_target_dependencies(vive_mujoco_viewer
  rclcpp
  tf2
  tf2_ros
  geometry_msgs
  tf2_geometry_msgs
)

target_include_directories(vive_mujoco_viewer PRIVATE
  /home/jongwon/anaconda3/envs/mujoco/lib/python3.10/site-packages/mujoco/include
)

target_link_libraries(vive_mujoco_viewer
  /home/jongwon/anaconda3/envs/mujoco/lib/python3.10/site-packages/mujoco/libmujoco.so.3.6.0
  glfw
)

set_target_properties(vive_mujoco_viewer PROPERTIES
  BUILD_RPATH "/home/jongwon/anaconda3/envs/mujoco/lib/python3.10/site-packages/mujoco"
  INSTALL_RPATH "/home/jongwon/anaconda3/envs/mujoco/lib/python3.10/site-packages/mujoco"
)

install(TARGETS
  vive_mujoco_viewer
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY model
  DESTINATION share/${PROJECT_NAME}
)

ament_package()