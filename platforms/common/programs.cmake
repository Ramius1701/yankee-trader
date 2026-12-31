# Sources of the seven programs, for the Linux and the Windows build.
# PLATFORM_SRC are the platform's own files, PLATFORM_LIBS what it links with.

set(COMMON ${CMAKE_CURRENT_LIST_DIR})
file(GLOB CORE_SRC ${COMMON}/src/*.C)
list(REMOVE_ITEM CORE_SRC ${COMMON}/src/YTHOST.C ${COMMON}/src/PLATPOS.C)

set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_compile_options(-x c -Wall -Wextra -Werror)
include_directories(${COMMON}/include)

file(GLOB PROG_SRC ${COMMON}/utils/*.C)
set_source_files_properties(${CORE_SRC} ${PROG_SRC} ${PLATFORM_SRC}
     ${COMMON}/src/YTHOST.C PROPERTIES LANGUAGE C)

add_library(ytcore STATIC ${CORE_SRC} ${PLATFORM_SRC})
add_library(ytcon STATIC ${COMMON}/utils/YTCON.C)

function(program NAME)
     add_executable(${NAME} ${ARGN})
     target_link_libraries(${NAME} ${PLATFORM_LIBS})
     set_target_properties(${NAME} PROPERTIES LINKER_LANGUAGE C)
endfunction()

program(YT ${COMMON}/src/YTHOST.C)
target_link_libraries(YT ytcore ${PLATFORM_LIBS})
foreach(PAIR YT-INIT:PINIT RMT-INIT:PREGEN YTMAINT:PMAINT PORTNAME:PNAME
          YTCONFIG:YTCFG LOCAL:YTLOCAL)
     string(REPLACE ":" ";" PAIR ${PAIR})
     list(GET PAIR 0 NAME)
     list(GET PAIR 1 FILE)
     program(${NAME} ${COMMON}/utils/${FILE}.C)
     target_link_libraries(${NAME} ytcon ytcore ${PLATFORM_LIBS})
endforeach()
