    add_executable(brainfk_compiler_tests
            brainfk/parser/tokenize_test.cc
            brainfk/parser/parse_test.cc)
    brainfk_setup_target(brainfk_compiler_tests)
    target_link_libraries(brainfk_compiler_tests PRIVATE brainfk_core brainfk_lang brainfk_compiler fmt)
    brainfk_setup_testing_target(brainfk_compiler_tests)
