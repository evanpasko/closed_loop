cmake_minimum_required(VERSION 3.20)
project(closed_loop VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(CLOSED_LOOP_BUILD_TESTS "Build tests" ON)
option(CLOSED_LOOP_BUILD_PROJECTS "Build projects" ON)

# Uncomment as you add each target's CMakeLists.txt:
add_subdirectory(libs/core)
# add_subdirectory(libs/sim)
# add_subdirectory(libs/control)
#
# if(CLOSED_LOOP_BUILD_PROJECTS)
#   add_subdirectory(projects/cartpole_balance)
#   add_subdirectory(projects/quadruped_walk)
#   add_subdirectory(projects/arm_tracking)
# endif()
#
# if(CLOSED_LOOP_BUILD_TESTS)
#   enable_testing()
#   add_subdirectory(tests)
# endif()
