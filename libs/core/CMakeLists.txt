# libs/core/CMakeLists.txt
#
# This file defines the "core" library target. The root CMakeLists.txt pulls it
# in with:
#   add_subdirectory(libs/core)
#
# After that, other targets can depend on it with:
#   target_link_libraries(my_thing PRIVATE closed_loop::core)

# -----------------------------------------------------------------------------
# Header-only for now
# -----------------------------------------------------------------------------
# You currently only have headers under include/, no .cpp files under src/.
# An INTERFACE library is the right CMake shape for that: it has no compiled
# object files of its own, but it still propagates include paths (and later
# compile flags / dependencies) to anything that links against it.
add_library(core INTERFACE)

# Namespaced alias. Prefer linking against closed_loop::core so typos fail
# early and all libraries share one naming convention.
add_library(closed_loop::core ALIAS core)

# Make headers visible to consumers as:
#   #include "closed_loop/core/2D_robot.hpp"
#
# BUILD_INTERFACE  -> used while developing from this source tree
# INSTALL_INTERFACE -> used if you later install/package the library
target_include_directories(core
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Optional: require C++20 for anyone who links core.
# (The root already sets CMAKE_CXX_STANDARD 20; this makes the requirement
# explicit on the target itself.)
target_compile_features(core INTERFACE cxx_std_20)

# -----------------------------------------------------------------------------
# When you add .cpp files, switch to a compiled library instead
# -----------------------------------------------------------------------------
# Replace the INTERFACE block above with something like:
#
#   add_library(core
#     src/2D_robot.cpp
#     # src/another_file.cpp
#   )
#   add_library(closed_loop::core ALIAS core)
#
#   target_include_directories(core
#     PUBLIC
#       $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
#       $<INSTALL_INTERFACE:include>
#   )
#
#   target_compile_features(core PUBLIC cxx_std_20)
#
# Notes on PUBLIC vs INTERFACE vs PRIVATE:
#   PUBLIC    - applies to this target AND anything that links it
#               (use for headers/deps that appear in your public .hpp files)
#   INTERFACE - applies only to consumers (header-only libraries)
#   PRIVATE   - applies only while compiling this library's .cpp files
