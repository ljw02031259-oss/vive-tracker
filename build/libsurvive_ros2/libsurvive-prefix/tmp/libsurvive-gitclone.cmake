# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

if(EXISTS "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp/libsurvive-gitclone-lastrun.txt" AND EXISTS "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp/libsurvive-gitinfo.txt" AND
  "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp/libsurvive-gitclone-lastrun.txt" IS_NEWER_THAN "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp/libsurvive-gitinfo.txt")
  message(STATUS
    "Avoiding repeated git clone, stamp file is up to date: "
    "'/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp/libsurvive-gitclone-lastrun.txt'"
  )
  return()
endif()

execute_process(
  COMMAND ${CMAKE_COMMAND} -E rm -rf "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive"
  RESULT_VARIABLE error_code
)
if(error_code)
  message(FATAL_ERROR "Failed to remove directory: '/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive'")
endif()

# try the clone 3 times in case there is an odd git clone issue
set(error_code 1)
set(number_of_tries 0)
while(error_code AND number_of_tries LESS 3)
  execute_process(
    COMMAND "/usr/bin/git"
            clone --no-checkout --config "advice.detachedHead=false" "https://github.com/cntools/libsurvive.git" "libsurvive"
    WORKING_DIRECTORY "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src"
    RESULT_VARIABLE error_code
  )
  math(EXPR number_of_tries "${number_of_tries} + 1")
endwhile()
if(number_of_tries GREATER 1)
  message(STATUS "Had to git clone more than once: ${number_of_tries} times.")
endif()
if(error_code)
  message(FATAL_ERROR "Failed to clone repository: 'https://github.com/cntools/libsurvive.git'")
endif()

execute_process(
  COMMAND "/usr/bin/git"
          checkout "32cf62c52744fdc32003ef8169e8b81f6f31526b" --
  WORKING_DIRECTORY "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive"
  RESULT_VARIABLE error_code
)
if(error_code)
  message(FATAL_ERROR "Failed to checkout tag: '32cf62c52744fdc32003ef8169e8b81f6f31526b'")
endif()

set(init_submodules TRUE)
if(init_submodules)
  execute_process(
    COMMAND "/usr/bin/git" 
            submodule update --recursive --init 
    WORKING_DIRECTORY "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive"
    RESULT_VARIABLE error_code
  )
endif()
if(error_code)
  message(FATAL_ERROR "Failed to update submodules in: '/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive'")
endif()

# Complete success, update the script-last-run stamp file:
#
execute_process(
  COMMAND ${CMAKE_COMMAND} -E copy "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp/libsurvive-gitinfo.txt" "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp/libsurvive-gitclone-lastrun.txt"
  RESULT_VARIABLE error_code
)
if(error_code)
  message(FATAL_ERROR "Failed to copy script-last-run stamp file: '/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp/libsurvive-gitclone-lastrun.txt'")
endif()
