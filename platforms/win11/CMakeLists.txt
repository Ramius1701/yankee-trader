cmake_minimum_required(VERSION 3.10)
project(yankeetrader C)

if(NOT CMAKE_BUILD_TYPE)
     set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")
set(PLATFORM_SRC ${CMAKE_SOURCE_DIR}/PLATWIN.C)
set(PLATFORM_LIBS ws2_32)
include(${CMAKE_SOURCE_DIR}/../common/programs.cmake)
