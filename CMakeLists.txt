cmake_minimum_required(VERSION 4.5.0)

project(stompd
    VERSION 0.0.1
    LANGUAGES CXX)

option(STOMPD_BUILD_ENGINE "Build the audio engine" ON)
option(STOMPD_BUILD_UI "Build the Qt UI" ON)
option(STOMPD_RUN_IN_VM "Make SDK builds runnable in the VM using the SDK sysroot" OFF)
if(STOMPD_RUN_IN_VM AND CMAKE_SYSROOT)
    add_link_options(
        "LINKER:--dynamic-linker=${CMAKE_SYSROOT}/lib/ld-linux-aarch64.so.1"
        "LINKER:--disable-new-dtags"
        "LINKER:-rpath,${CMAKE_SYSROOT}/usr/lib:${CMAKE_SYSROOT}/lib")
endif()

include(GNUInstallDirs)
include(CTest)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(STOMPD_BUILD_ENGINE)
    add_subdirectory(engine)
endif()
if(STOMPD_BUILD_UI)
    add_subdirectory(ui)
endif()
