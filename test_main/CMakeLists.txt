add_library(brainfk_test_main src/main.cc)
brainfk_setup_target(brainfk_test_main)

target_link_libraries(brainfk_test_main PRIVATE brainfk_core GTest::gtest)