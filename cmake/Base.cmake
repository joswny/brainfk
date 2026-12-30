function(brainfk_str_to_bool result input)
    if (${input})
        set(${result} 1)
        return(PROPAGATE ${result})
    else ()
        set(${result} 0)
        return(PROPAGATE ${result})
    endif ()
endfunction()

function(brainfk_setup_target target)
    brainfk_str_to_bool(brainfk_test_support_bool ${BRAINFK_TEST_SUPPORT})
    target_compile_definitions(${target}
            PRIVATE
            BFK_TEST_SUPPORT=${brainfk_test_support_bool}
    )
    target_compile_options(${target}
            PRIVATE
            $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU,Clang,AppleClang>>:-O0 -g>
            # Use GDB-specific debug info when compiling with GCC in Debug mode
            $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU>>:-ggdb3>
            # Use LLDB-specific debug info when compiling with Clang/AppleClang in Debug mode
            $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang,AppleClang>>:-glldb>
            # Enable standard library runtime checks in Debug mode
            $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU,Clang>>:-D_GLIBCXX_DEBUG>
    )
    if (BRAINFK_ENABLE_ASAN)
        target_compile_options(${target}
                PRIVATE
                $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU,Clang,AppleClang>>:-fsanitize=address -g -fno-omit-frame-pointer>
                $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang,AppleClang>>:-mllvm -asan-globals=0>
                $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU>>:--param asan-globals=0>
        )
        target_link_options(${target}
                PRIVATE
                $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU,Clang,AppleClang>>:-fsanitize=address>
        )
    endif ()
endfunction()