# Install script for directory: /home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-install")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-cli" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-cli")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-cli"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE EXECUTABLE FILES "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/survive-cli")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-cli" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-cli")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-cli"
         OLD_RPATH "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-cli")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/CMakeFiles/survive-cli.dir/install-cxx-module-bmi-Release.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/api_example" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/api_example")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/api_example"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE EXECUTABLE FILES "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/api_example")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/api_example" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/api_example")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/api_example"
         OLD_RPATH "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/api_example")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/CMakeFiles/api_example.dir/install-cxx-module-bmi-Release.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/sensors-readout" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/sensors-readout")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/sensors-readout"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE EXECUTABLE FILES "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/sensors-readout")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/sensors-readout" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/sensors-readout")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/sensors-readout"
         OLD_RPATH "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/sensors-readout")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/CMakeFiles/sensors-readout.dir/install-cxx-module-bmi-Release.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-solver" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-solver")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-solver"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE EXECUTABLE FILES "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/survive-solver")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-solver" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-solver")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-solver"
         OLD_RPATH "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-solver")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/CMakeFiles/survive-solver.dir/install-cxx-module-bmi-Release.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-buttons" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-buttons")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-buttons"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE EXECUTABLE FILES "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/survive-buttons")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-buttons" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-buttons")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-buttons"
         OLD_RPATH "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/survive-buttons")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/CMakeFiles/survive-buttons.dir/install-cxx-module-bmi-Release.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE PROGRAM FILES "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/useful_files/survive-websocketd")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE DIRECTORY FILES "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/include/libsurvive")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/libsurvive/redist" TYPE FILE FILES
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/CNFG3D.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/CNFGFunctions.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/CNFGRasterizer.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/crc32.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/dclapack.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/dclhelpers.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/dirent.windows.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/glutil.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/hidapi.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/jsmn.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/json_helpers.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/linmath.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/os_generic.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/os_generic.unix.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/os_generic.windows.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/puff.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/symbol_enumerator.h"
    "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive/redist/variance.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/survive.pc")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.
  include("/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/libs/cnmatrix/cmake_install.cmake")
  include("/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/libs/cnkalman/cmake_install.cmake")
  include("/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/redist/cmake_install.cmake")
  include("/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/src/cmake_install.cmake")
  include("/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/tools/cmake_install.cmake")

endif()

if(CMAKE_INSTALL_COMPONENT)
  set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
file(WRITE "/home/jongwon/vive_ws/build/libsurvive_ros2/libsurvive-prefix/src/libsurvive-build/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
