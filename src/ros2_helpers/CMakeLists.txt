cmake_minimum_required(VERSION 3.8)
project(ros2_helpers)

function(link_dependencies target)
  set(visibility "")
  set(include_visibility PUBLIC)
  foreach(dependency IN LISTS ARGN)
    if(dependency MATCHES "^(PUBLIC|PRIVATE|INTERFACE)$")
      set(visibility ${dependency})
      set(include_visibility ${dependency})
    else()
      target_include_directories(${target} ${include_visibility} ${${dependency}_INCLUDE_DIRS})
      target_link_libraries(${target} ${visibility} ${${dependency}_TARGETS} ${${dependency}_LIBRARIES})
    endif()
  endforeach()
endfunction()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(std_msgs REQUIRED)

# Export includes so dependent packages can find your headers
ament_export_include_directories(include)
ament_export_dependencies(rclcpp rclcpp_lifecycle std_msgs)

install(
  DIRECTORY include/
  DESTINATION include
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()

  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(test_float_param_range test/test_float_param_range.cpp)
  target_include_directories(test_float_param_range PRIVATE include)
  link_dependencies(test_float_param_range rclcpp rclcpp_lifecycle)
endif()

ament_package()
