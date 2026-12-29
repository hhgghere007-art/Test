cmake_minimum_required(VERSION 3.18)
project(ffpanel C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 -fPIC -Wall -Wextra -Wno-unused-parameter")

add_library(ffpanel SHARED
    src/mem_engine.c
    src/esp.c
    src/aim.c
    src/config.c
    src/hook.c
    src/jni_bridge.c
)

target_include_directories(ffpanel PRIVATE include)

target_link_libraries(ffpanel log)
