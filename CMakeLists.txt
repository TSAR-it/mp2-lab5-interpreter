cmake_minimum_required(VERSION 3.20)
project(interpreter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
option(BUILD_SAMPLES "Build the console example" ON)

add_subdirectory(src)
if(BUILD_SAMPLES)
  add_subdirectory(samples)
endif()

if(BUILD_TESTING)
  option(BUILD_GMOCK "Build Google Mock" OFF)
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  add_subdirectory(gtest/googletest-1.18.0 EXCLUDE_FROM_ALL)
  add_subdirectory(test)
endif()
