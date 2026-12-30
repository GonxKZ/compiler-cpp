# Test driver.first-program. Compiles, links and, on Windows, runs the first program, with the
# real programs and nothing of ours in the middle.
#
# COMPILER: the one of this project.
# LINKER: lld-link, or link.exe on Windows.
# READOBJ: llvm-readobj, or nothing.
# CAN_RUN: whether this system can run the result.

cmake_minimum_required(VERSION 3.25)

# run(<expected exit code> <command>...) leaves in `output` what the command has written.
function(run expected)
    execute_process(COMMAND ${ARGN}
        RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE output)
    if(NOT result STREQUAL expected)
        list(JOIN ARGN " " command)
        message(FATAL_ERROR "Expected ${expected}, got ${result}: ${command}\n${output}")
    endif()
    set(output "${output}" PARENT_SCOPE)
endfunction()

file(WRITE ret42.cpp "int main() { return 42; }\n")
run(0 "${COMPILER}" -c ret42.cpp -o ret42.obj)
if(READOBJ)
    run(0 "${READOBJ}" --all ret42.obj)
    if(output MATCHES "warning" OR NOT output MATCHES "Name: main")
        message(FATAL_ERROR "llvm-readobj does not like the object:\n${output}")
    endif()
endif()

run(0 "${LINKER}" /entry:main /subsystem:console /nodefaultlib /WX /out:ret42.exe ret42.obj)
if(CAN_RUN)
    run(42 "${CMAKE_CURRENT_BINARY_DIR}/ret42.exe")
elseif(NOT EXISTS ret42.exe)
    message(FATAL_ERROR "The linker has not written ret42.exe:\n${output}")
endif()
