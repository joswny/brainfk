    add_executable(brainfk_lang_tests
            brainfk/lang/value_test.cc)
    brainfk_setup_target(brainfk_lang_tests)
    brainfk_setup_testing_target(brainfk_lang_tests)
    target_link_libraries(brainfk_lang_tests PRIVATE brainfk_lang brainfk_core fmt)
