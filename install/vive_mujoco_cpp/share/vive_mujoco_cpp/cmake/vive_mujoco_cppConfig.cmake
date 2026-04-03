# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_vive_mujoco_cpp_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED vive_mujoco_cpp_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(vive_mujoco_cpp_FOUND FALSE)
  elseif(NOT vive_mujoco_cpp_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(vive_mujoco_cpp_FOUND FALSE)
  endif()
  return()
endif()
set(_vive_mujoco_cpp_CONFIG_INCLUDED TRUE)

# output package information
if(NOT vive_mujoco_cpp_FIND_QUIETLY)
  message(STATUS "Found vive_mujoco_cpp: 0.0.1 (${vive_mujoco_cpp_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'vive_mujoco_cpp' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT vive_mujoco_cpp_DEPRECATED_QUIET)
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(vive_mujoco_cpp_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${vive_mujoco_cpp_DIR}/${_extra}")
endforeach()
