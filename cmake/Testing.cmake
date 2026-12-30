function(brainfk_setup_testing)
    message(STATUS "[Brainfk] Setting up testing")

    include(CTest)
    enable_testing()
endfunction()

function(brainfk_setup_test_support)
    set(oneValueArgs TARGET)
    set(multiValueArgs SOURCES)
    cmake_parse_arguments(PARSE_ARGV 0 arg "" "${oneValueArgs}" "${multiValueArgs}")

    message(STATUS "[Brainfk] Setting up test support for target ${arg_TARGET}")

    target_sources("${arg_TARGET}" PRIVATE "${arg_SOURCES}")
    target_link_libraries(${arg_TARGET}
            PUBLIC
            GTest::gtest
    )
endfunction()

function(brainfk_setup_testing_target target)
    message(STATUS "[Brainfk] Setting up testing target ${target}")

    target_link_libraries("${target}" PRIVATE brainfk_test_main)

    include(GoogleTest)
    gtest_discover_tests("${target}" DISCOVERY_MODE PRE_TEST)
endfunction()