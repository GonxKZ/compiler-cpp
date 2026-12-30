# cpp20_add_module(<name> [SOURCES <file>...] HEADERS <file>... [DEPENDS <module>...])
#
# Adds the library cpp20-compiler::<name> for the calling folder. SOURCES are
# relative to that folder, and HEADERS to the same folder in include/compiler/. Without
# SOURCES there is nothing to compile: the module is only its headers.
# DEPENDS lists the modules it uses, without the cpp20-compiler:: prefix.
function(cpp20_add_module name)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "SOURCES;HEADERS;DEPENDS")

    set(include_dir "${PROJECT_SOURCE_DIR}/include")
    cmake_path(RELATIVE_PATH CMAKE_CURRENT_SOURCE_DIR BASE_DIRECTORY "${PROJECT_SOURCE_DIR}/src"
        OUTPUT_VARIABLE folder)
    list(TRANSFORM arg_HEADERS PREPEND "${include_dir}/compiler/${folder}/")
    list(TRANSFORM arg_DEPENDS PREPEND "cpp20-compiler::")

    set(target cpp20-compiler-${name})
    if(arg_SOURCES)
        set(scope PUBLIC)
        add_library(${target} STATIC ${arg_SOURCES})
        cpp20_enable_warnings(${target})
    else()
        set(scope INTERFACE)
        add_library(${target} INTERFACE)
    endif()
    add_library(cpp20-compiler::${name} ALIAS ${target})
    target_sources(${target} ${scope}
        FILE_SET HEADERS BASE_DIRS "${include_dir}" FILES ${arg_HEADERS})
    target_link_libraries(${target} ${scope} ${arg_DEPENDS})
    # Compiles each header on its own, to catch the ones that miss an include.
    set_target_properties(${target} PROPERTIES VERIFY_INTERFACE_HEADER_SETS ON)
    cpp20_register_sources(${arg_SOURCES} ${arg_HEADERS})
endfunction()
