    add_executable(brainfk_runtime_test
            brainfk/runtime/state_test.cc
            brainfk/runtime/tape_test.cc)
    brainfk_setup_target(brainfk_runtime_test)
    target_link_libraries(brainfk_runtime_test PRIVATE brainfk_runtime brainfk_lang brainfk_core)
    brainfk_setup_testing_target(brainfk_runtime_test)
