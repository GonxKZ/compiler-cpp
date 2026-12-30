# The programs of tests/programs, tests/errors and tests/unsupported, which run.py checks with
# this compiler and with the ones that say what is right. docs/pruebas.md explains it.

if(WIN32)
    # There, python3 can be a program that only opens the store of Windows.
    cpp20_find_tool(PYTHON3 python python3)
    cpp20_find_tool(CL cl)
else()
    cpp20_find_tool(PYTHON3 python3 python)
    find_program(WINE wine)
    if(NOT WINE)
        message(STATUS "Not found: wine. The programs of the tests will be linked, but not run")
    endif()
endif()

if(NOT TARGET cpp20-compiler-runtime)
    add_subdirectory("${PROJECT_SOURCE_DIR}/runtime" runtime)
endif()
set(runtime "")
if(TARGET cpp20-compiler-runtime)
    set(runtime "$<TARGET_PROPERTY:cpp20-compiler-runtime,BINARY_DIR>")
endif()

# What run.py needs to know, so that a person can also call it by hand.
file(GENERATE OUTPUT "${PROJECT_BINARY_DIR}/harness.json" CONTENT "{
  \"compiler\": \"$<TARGET_FILE:cpp20-compiler>\",
  \"clang\": \"$<$<BOOL:${CLANG}>:${CLANG}>\",
  \"lld-link\": \"$<$<BOOL:${LLD_LINK}>:${LLD_LINK}>\",
  \"cl\": \"$<$<BOOL:${CL}>:${CL}>\",
  \"wine\": \"$<$<BOOL:${WINE}>:${WINE}>\",
  \"runtime\": \"${runtime}\"
}
")

# add_harness_test(<module> NAME <name> LABEL <label> [TOOLS <variable>...]
#                  COMMAND <script> <argument>...)
#
# Adds a test that runs one of the scripts of this folder.
function(add_harness_test module)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "NAME;LABEL" "TOOLS;COMMAND")
    list(POP_FRONT arg_COMMAND script)
    cpp20_add_test(${module} NAME ${arg_NAME} LABEL ${arg_LABEL}
        COMMAND "${PYTHON3}" -X utf8 "${CMAKE_CURRENT_SOURCE_DIR}/${script}" ${arg_COMMAND}
        TOOLS PYTHON3 ${arg_TOOLS})
    # The limit of the presets, one minute, is for a single case, and each script has many.
    set_tests_properties(${module}.${arg_NAME} PROPERTIES TIMEOUT 1800)
endfunction()

# add_programs_test(<module> NAME <name> LABEL <label> [TOOLS <variable>...]
#                   COMMAND <script> <argument>...)
#
# The same, with a script that compiles many programs and uses all the processors. If it fails,
# they stay in the folder of the test, which is the one of its name: two tests cannot have the
# same one, even if their modules are different.
function(add_programs_test module)
    add_harness_test(${module} ${ARGN} --build "${PROJECT_BINARY_DIR}" --keep .)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "NAME" "")
    set_tests_properties(${module}.${arg_NAME} PROPERTIES RUN_SERIAL ON)
endfunction()

foreach(name IN ITEMS cases random_programs ranges run scope toolchains)
    add_harness_test(harness NAME ${name} LABEL unit COMMAND test_${name}.py)
endforeach()
add_harness_test(programs NAME coverage LABEL programs COMMAND scope.py)
if(WIN32)
    add_harness_test(runtime NAME exports LABEL unit COMMAND check_exports.py)
endif()

# What this compiler does. On Windows it links as cl.exe does, and on Linux, with runtime/.
set(linker CLANG LLD_LINK)
if(WIN32)
    set(linker CL)
endif()
add_programs_test(programs NAME results LABEL programs TOOLS ${linker} COMMAND run.py programs)
add_programs_test(errors NAME places LABEL errors COMMAND run.py errors)
add_programs_test(unsupported NAME names LABEL errors COMMAND run.py unsupported)
# While none of them is right, run.py says that it has checked nothing.
set_tests_properties(programs.results errors.places unsupported.names PROPERTIES
    SKIP_REGULAR_EXPRESSION "^Skipped: ")

# What the programs have to do, which does not depend on this compiler.
foreach(compiler IN ITEMS clang ubsan)
    add_programs_test(reference NAME programs.${compiler} LABEL reference TOOLS CLANG LLD_LINK
        COMMAND run.py programs --with ${compiler})
endforeach()
foreach(folder IN ITEMS errors unsupported)
    add_programs_test(reference NAME ${folder}.clang LABEL reference TOOLS CLANG
        COMMAND run.py ${folder} --with clang)
endforeach()
set(agree ubsan)
if(WIN32)
    list(APPEND agree cl)
    foreach(folder IN ITEMS programs errors)
        add_programs_test(reference NAME ${folder}.cl LABEL reference TOOLS CL
            COMMAND run.py ${folder} --with cl)
    endforeach()
endif()
add_programs_test(reference NAME random LABEL reference TOOLS CLANG LLD_LINK
    COMMAND random_programs.py 1 200 --with ${agree})
