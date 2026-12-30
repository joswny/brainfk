add_library(brainfk_compiler STATIC
        src/brainfk/parser/token.cc
        src/brainfk/parser/span.cc
        src/brainfk/parser/token_stream.cc
        src/brainfk/parser/tokenize.cc
        src/brainfk/parser/parse.cc
)
brainfk_setup_target(brainfk_compiler)

target_include_directories(brainfk_compiler PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(brainfk_compiler
        PRIVATE
        brainfk_core
        brainfk_lang
        fmt
)
