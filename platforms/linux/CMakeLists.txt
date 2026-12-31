cmake_minimum_required(VERSION 3.10)
project(yankeetrader C)

if(NOT CMAKE_BUILD_TYPE)
     set(CMAKE_BUILD_TYPE Release)
endif()

add_definitions(-D_DEFAULT_SOURCE)
set(PLATFORM_SRC ${CMAKE_SOURCE_DIR}/PLATLNX.C
     ${CMAKE_SOURCE_DIR}/../common/src/PLATPOS.C)
set(PLATFORM_LIBS m)
include(${CMAKE_SOURCE_DIR}/../common/programs.cmake)
