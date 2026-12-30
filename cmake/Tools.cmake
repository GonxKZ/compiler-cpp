# cpp20_find_tool(<variable> <program>...)
#
# Looks for a program that some tests need and that building the project does not,
# such as llvm-readobj, and leaves its path in <variable>. With several names, the
# first one that is installed wins. The tests name the variable in TOOLS:
#
#   cpp20_find_tool(LLVM_READOBJ llvm-readobj-21 llvm-readobj)
#   cpp20_add_test(coff NAME headers COMMAND ... TOOLS LLVM_READOBJ)
#
# Without the program, those tests are skipped. The option
# CPP20_COMPILER_REQUIRE_TOOLS stops the configuration instead: the CI turns it on,
# because nobody would notice there that a test no longer runs.
#
# Call it only on the systems where the test has to run. A program that is never
# required, such as Wine, does not need this function but find_program().
function(cpp20_find_tool variable)
    find_program(${variable} NAMES ${ARGN})
    if(${variable})
        return()
    endif()

    list(JOIN ARGN " or " names)
    if(CPP20_COMPILER_REQUIRE_TOOLS)
        message(FATAL_ERROR "Not found: ${names}. "
            "With CPP20_COMPILER_REQUIRE_TOOLS, the tests that need it cannot be skipped.")
    endif()
    message(STATUS "Not found: ${names}. The tests that need it will be skipped")
    # In the cache, as the path of a tool is: the test can be in another folder.
    set(${variable}_NAMES "${names}" CACHE INTERNAL "What the tests that need it say")
endfunction()
