cmake_minimum_required(VERSION 3.8)
project(pkg1)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

#message(STATUS "LIBUSBP_INCLUDE_DIR: ${LIBUSBP_INCLUDE_DIR}")
#message(STATUS "LIBUSBP_LIBRARY: ${LIBUSBP_LIBRARY}")*/
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(global_messages REQUIRED)
find_package(PkgConfig REQUIRED)


ament_export_include_directories(include)

add_executable(node src/node.cpp)

ament_target_dependencies(node
  rclcpp
  sensor_msgs
  geometry_msgs
  std_msgs
  global_messages
)

install(TARGETS
  node
  DESTINATION lib/${PROJECT_NAME}
)

ament_export_include_directories(include)

ament_package()
