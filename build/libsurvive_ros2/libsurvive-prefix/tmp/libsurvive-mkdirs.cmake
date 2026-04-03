# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive"
  "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build"
  "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix"
  "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/tmp"
  "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp"
  "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src"
  "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-stamp${cfgdir}") # cfgdir has leading slash
endif()
