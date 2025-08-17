cmake_minimum_required(VERSION 4.0)
project(mochi_sdk C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 20)

add_subdirectory("vendor")

include_directories("include")

set(LAUNCHER_SRCS
    "include/mochi/config.h"
    "include/mochi/defs.h"
    "include/mochi/api.h"
    "src/launcher/app.hpp"
    "src/launcher/app.cpp"
    "src/launcher/main.cpp"
    src/launcher/string.cpp
    src/launcher/util.hpp
    src/launcher/util.cpp
    src/launcher/memory.cpp
)

add_executable(launcher ${LAUNCHER_SRCS})
target_link_libraries(launcher SDL3::SDL3 mimalloc-obj EASTL)
target_include_directories(launcher PRIVATE "src/launcher")
