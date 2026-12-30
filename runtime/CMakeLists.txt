# Builds what links a program without the libraries of Visual Studio: the object that starts it
# and what the linker has to know of two DLLs that come with Windows.
cpp20_find_tool(CLANG clang-21 clang)
cpp20_find_tool(LLD_LINK lld-link-21 lld-link)
if(NOT CLANG OR NOT LLD_LINK)
    message(STATUS "runtime/ is not built: it needs Clang and lld-link")
    return()
endif()

add_custom_command(OUTPUT start.obj
    COMMAND "${CLANG}" --target=x86_64-pc-windows-msvc -O2 -Wall -Wextra -Wpedantic -Werror
        -c "${CMAKE_CURRENT_SOURCE_DIR}/start.c" -o start.obj
    DEPENDS start.c
    VERBATIM)
foreach(library IN ITEMS msvcrt kernel32)
    add_custom_command(OUTPUT ${library}.lib
        COMMAND "${LLD_LINK}" /lib /machine:x64
            "/def:${CMAKE_CURRENT_SOURCE_DIR}/${library}.def" /out:${library}.lib
        DEPENDS ${library}.def
        VERBATIM)
endforeach()
add_custom_target(cpp20-compiler-runtime ALL DEPENDS start.obj msvcrt.lib kernel32.lib)
