add_library(brainfk_core
        STATIC
        src/brainfk/result.cc
        src/brainfk/errors.cc
        include/brainfk/formatting.h
        include/brainfk/bitflags.h
        src/brainfk/bitflags.cc
        include/brainfk/common.h
        include/brainfk/unicode.h
        src/brainfk/formatting.cc
        src/brainfk/logging.cc
)
brainfk_setup_target(brainfk_core)

target_include_directories(brainfk_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(brainfk_core PUBLIC fmt)

if (BRAINFK_TEST_SUPPORT)
    brainfk_setup_test_support(
            TARGET brainfk_core
            SOURCES src/brainfk/result_matchers.cc
    )
endif ()