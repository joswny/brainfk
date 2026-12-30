add_library(brainfk_runtime
        STATIC
        src/brainfk/runtime/tape.cc
        src/brainfk/runtime/program.cc
        src/brainfk/runtime/state.cc
)
brainfk_setup_target(brainfk_runtime)

target_include_directories(brainfk_runtime PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(brainfk_runtime
        PRIVATE
        brainfk_core
        brainfk_lang
)