add_executable(brainfk_cli src/brainfk/cli/main.cc)
brainfk_setup_target(brainfk_cli)

target_include_directories(brainfk_cli PRIVATE src/)
target_link_libraries(brainfk_cli
        PRIVATE
        brainfk_core
        brainfk_lang
        brainfk_runtime
        brainfk_compiler
        CLI11::CLI11
)