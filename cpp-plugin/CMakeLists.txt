cmake_minimum_required(VERSION 3.18)
project(UltimateTTTLogic)

set(CMAKE_CXX_STANDARD 17)

# Find JNI package for header inclusion
find_package(JNI REQUIRED)
include_directories(${JNI_INCLUDE_DIRS})

add_library(UltimateTTTLogic SHARED
    src/GameLogic.cpp
    src/jni_bridge.cpp
)

if(ANDROID)
    find_library(log-lib log)
    target_link_libraries(UltimateTTTLogic ${log-lib})
endif()
