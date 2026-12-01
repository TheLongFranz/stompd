cmake_minimum_required(VERSION 4.5.0)

add_executable(stompd-engine src/main.cpp)

add_library(stompd_core_stompd_core)
add_library(stompd_core::stompd_core ALIAS stompd_core_stompd_core)

target_sources(stompd_core_stompd_core
    PUBLIC FILE_SET CXX_MODULES
    BASE_DIRS ${PROJECT_SOURCE_DIR}/engine/
    FILES
    core/audio_device.cppm
    core/audio_processor.cppm)

set_property(TARGET stompd_core_stompd_core PROPERTY EXPORT_NAME ${PROJECT_NAME})

target_compile_features(stompd_core_stompd_core PUBLIC cxx_std_26)
target_compile_features(stompd-engine PUBLIC cxx_std_26)

find_package(ALSA REQUIRED)
target_link_libraries(stompd_core_stompd_core PUBLIC ALSA::ALSA)
target_link_libraries(stompd-engine PRIVATE stompd_core::stompd_core)

install(TARGETS stompd-engine RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
if(BUILD_TESTING)
    add_subdirectory(test)
endif()
