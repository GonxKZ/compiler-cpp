# Keeps track of which files the build knows about, so that none is left out
# without anyone noticing.

# Records files as part of the build. Call it even for a target that this
# configuration skips, such as a fuzz target with GCC.
function(cpp20_register_sources)
    foreach(source IN LISTS ARGN)
        cmake_path(ABSOLUTE_PATH source NORMALIZE)
        cmake_path(RELATIVE_PATH source BASE_DIRECTORY "${PROJECT_SOURCE_DIR}")
        set_property(GLOBAL APPEND PROPERTY CPP20_COMPILER_SOURCES "${source}")
    endforeach()
endfunction()

# Returns the patterns of cmake/unbuilt.txt as regular expressions.
function(cpp20_read_unbuilt out_regexes)
    set(regexes "")
    set(list_file "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/unbuilt.txt")
    if(EXISTS "${list_file}")
        file(STRINGS "${list_file}" lines REGEX "^[^#]")
        foreach(line IN LISTS lines)
            if(NOT line MATCHES "^([^ ]+) +P[0-9][0-9] +[^ ]")
                message(FATAL_ERROR
                    "cmake/unbuilt.txt: a line needs a pattern, a package and a reason: ${line}")
            endif()
            string(REGEX REPLACE "([.+])" "\\\\\\1" regex "${CMAKE_MATCH_1}")
            string(REPLACE "**" "<any>" regex "${regex}")
            string(REPLACE "*" "[^/]*" regex "${regex}")
            string(REPLACE "<any>" ".*" regex "${regex}")
            list(APPEND regexes "^${regex}$")
        endforeach()
    endif()
    set(${out_regexes} "${regexes}" PARENT_SCOPE)
endfunction()

# Adds every folder below the current one that has a CMakeLists.txt, except the
# ones in cmake/unbuilt.txt. A new folder joins the next build on its own: several
# people can add theirs at the same time without editing a shared list.
function(cpp20_add_subdirectories)
    cpp20_read_unbuilt(unbuilt)
    # Only if it exists: CMake would configure again in every build to look for it.
    if(EXISTS "${PROJECT_SOURCE_DIR}/cmake/unbuilt.txt")
        set_property(DIRECTORY APPEND PROPERTY
            CMAKE_CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/cmake/unbuilt.txt")
    endif()

    file(GLOB_RECURSE found CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*/CMakeLists.txt")
    foreach(list_file IN LISTS found)
        cmake_path(RELATIVE_PATH list_file BASE_DIRECTORY "${PROJECT_SOURCE_DIR}"
            OUTPUT_VARIABLE path)
        set(skip OFF)
        foreach(regex IN LISTS unbuilt)
            if(path MATCHES "${regex}")
                set(skip ON)
            endif()
        endforeach()
        if(NOT skip)
            cmake_path(GET list_file PARENT_PATH folder)
            add_subdirectory("${folder}")
        endif()
    endforeach()
endfunction()

# Adds the test sources.accounted, which compares the registered files with the
# ones on disk.
function(cpp20_add_source_check)
    get_property(sources GLOBAL PROPERTY CPP20_COMPILER_SOURCES)
    list(JOIN sources "\n" text)
    file(WRITE "${PROJECT_BINARY_DIR}/registered-sources.txt" "${text}\n")
    add_test(NAME sources.accounted
        COMMAND "${CMAKE_COMMAND}"
            -D "SOURCE_DIR=${PROJECT_SOURCE_DIR}"
            -D "REGISTERED=${PROJECT_BINARY_DIR}/registered-sources.txt"
            -P "${PROJECT_SOURCE_DIR}/cmake/CheckSources.cmake")
    set_tests_properties(sources.accounted PROPERTIES LABELS unit)
endfunction()
