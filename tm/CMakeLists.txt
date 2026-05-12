cmake_minimum_required(VERSION 3.5.0)
project(usisim_tm CXX C)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)



# USE_ROS2 was specified, so build library as ROS2 module and make rclcpp available in the RSC component.
# Find ROS 2 packages. Here you can add further packages if you need them.
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
set(CMAKE_PREFIX_PATH "${CMAKE_PREFIX_PATH} $ENV{AMENT_PREFIX_PATH}")


include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/../src/headers  ${rclcpp_INCLUDE_DIRS}  ${std_msgs_INCLUDE_DIRS} ${sensor_msgs_INCLUDE_DIRS}  $ENV{RSC_INSTALL}/include/usisim ${CMAKE_CURRENT_SOURCE_DIR}/../../include $ENV{RSC_INSTALL}/include/linmath $ENV{RSC_INSTALL}/include/basecomponent )
link_directories(${CMAKE_INSTALL_PREFIX}/lib  ${rclcpp_LIBRARY_DIRS}   ${std_msgs_LIBRARY_DIRS} ${sensor_msgs_LIBRARY_DIRS}  $ENV{RSC_INSTALL}/lib)

add_executable( tm tm.cpp )

ament_target_dependencies( tm
  rclcpp
  std_msgs
  sensor_msgs
)


target_link_libraries(
    tm
    basecomponent
    linmath
    usisim
    )

ament_package()
