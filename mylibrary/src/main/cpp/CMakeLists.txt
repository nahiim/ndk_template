
cmake_minimum_required(VERSION 3.22.1)
project("Plugin Template" VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(VULKAN_LIBRARY
    ${ANDROID_NDK}/toolchains/llvm/prebuilt/windows-x86_64/sysroot/usr/lib/x86_64-linux-android/33/libvulkan.so
)

#aarch64-linux-android
#arm-linux-androideabi
#i686-linux-android
#x86_64-linux-android

add_library(plugin SHARED
    plugin.cpp
    hdx/hdx.cpp)

target_include_directories(plugin PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(plugin PUBLIC
    ${VULKAN_LIBRARY}
    log)
