add_executable(tests src/test.cpp)

find_package(Catch2 3 QUIET)
if(NOT Catch2_FOUND)
    include(FetchContent)

    FetchContent_Declare(Catch2
        URL https://github.com/catchorg/Catch2/archive/644821ce28cb25d7992a4d0375b1d83214392592.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        SYSTEM
    )
    FetchContent_MakeAvailable(Catch2)

    set_target_properties(Catch2 Catch2WithMain PROPERTIES
        CXX_CLANG_TIDY ""
        CXX_SCAN_FOR_MODULES OFF)
endif()
include(Catch)

target_compile_features(tests PRIVATE cxx_std_26)

target_link_libraries(tests PRIVATE Catch2::Catch2WithMain)
target_link_libraries(tests PRIVATE stompd_core::stompd_core)

set(STOMPD_CORE_TEST_DEVICE "hw:Loopback,0" CACHE STRING "ALSA device the hardware tests open")
catch_discover_tests(tests DISCOVERY_MODE PRE_TEST
    PROPERTIES ENVIRONMENT "ALSA_MIN_DEVICE=${STOMPD_CORE_TEST_DEVICE}")
