# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/mnt/0DDE154F0DDE154F/MK/College/computer graphics HW/build/_deps/glfw-src"
  "/mnt/0DDE154F0DDE154F/MK/College/computer graphics HW/build/_deps/glfw-build"
  "/mnt/0DDE154F0DDE154F/MK/College/computer graphics HW/build/_deps/glfw-subbuild/glfw-populate-prefix"
  "/mnt/0DDE154F0DDE154F/MK/College/computer graphics HW/build/_deps/glfw-subbuild/glfw-populate-prefix/tmp"
  "/mnt/0DDE154F0DDE154F/MK/College/computer graphics HW/build/_deps/glfw-subbuild/glfw-populate-prefix/src/glfw-populate-stamp"
  "/mnt/0DDE154F0DDE154F/MK/College/computer graphics HW/build/_deps/glfw-subbuild/glfw-populate-prefix/src"
  "/mnt/0DDE154F0DDE154F/MK/College/computer graphics HW/build/_deps/glfw-subbuild/glfw-populate-prefix/src/glfw-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/mnt/0DDE154F0DDE154F/MK/College/computer graphics HW/build/_deps/glfw-subbuild/glfw-populate-prefix/src/glfw-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/mnt/0DDE154F0DDE154F/MK/College/computer graphics HW/build/_deps/glfw-subbuild/glfw-populate-prefix/src/glfw-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
