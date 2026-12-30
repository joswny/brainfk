    add_executable(brainfk_core_tests
            brainfk/result_test.cc)
    brainfk_setup_target(brainfk_core_tests)
    target_link_libraries(brainfk_core_tests PRIVATE brainfk_core)
    brainfk_setup_testing_target(brainfk_core_tests)
