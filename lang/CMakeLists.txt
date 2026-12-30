add_library(brainfk_lang
        STATIC
        src/brainfk/lang/value.cc
        src/brainfk/lang/instruction.cc
)
brainfk_setup_target(brainfk_lang)

target_include_directories(brainfk_lang PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(brainfk_lang
        PUBLIC
        brainfk_core
        PRIVATE
        fmt
)