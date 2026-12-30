cmake_minimum_required(VERSION 4.1)
project(brainfk VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BRAINFK_ENABLE_ASAN "Enable address sanitizer" OFF)
option(BRAINFK_BUILD_TESTING "Build tests" OFF)
option(BRAINFK_TEST_SUPPORT "Include test support code" OFF)

if (BRAINFK_BUILD_TESTING AND NOT DEFINED BRAINFK_TEST_SUPPORT)
    set(BRAINFK_TEST_SUPPORT ON)
endif ()

message(STATUS "[Brainfk] Build started")

include(FetchContent)
if (BRAINFK_BUILD_TESTING OR BRAINFK_TEST_SUPPORT)
    FetchContent_Declare(googletest
            URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif ()

include(cmake/Base.cmake)
include(cmake/Testing.cmake)

# Third party modules
add_subdirectory(third_party/fmt)
# struggling to isolate this line out of the commit where it isnt needed. cant figure out any other way.
# add_subdirectory(third_party/CLI11)


message(STATUS "[Brainfk] Running subprojects")

# Subprojects
add_subdirectory(core)
# struggling to isolate these lines out of the commit where they arent needed. cant figure out any other way.
# add_subdirectory(lang)
# add_subdirectory(runtime)
# add_subdirectory(compiler)
# add_subdirectory(brainfk_cli)

if (BRAINFK_BUILD_TESTING)
    brainfk_setup_testing()
    add_subdirectory(test_main)
    add_subdirectory(core/tests)
    # struggling to isolate these lines out of the commit where they arent needed. cant figure out any other way.
    #    add_subdirectory(lang/tests)
    #    add_subdirectory(runtime/tests)
    #    add_subdirectory(compiler/tests)
endif ()

message(STATUS "[Brainfk] Finished subprojects")

message(STATUS "[Brainfk] Build complete")