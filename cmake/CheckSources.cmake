# Test sources.accounted. Fails if a source file is neither compiled nor listed
# in cmake/unbuilt.txt.
#
# SOURCE_DIR: root of the repository.
# REGISTERED: file with the paths that the build registered, one per line.

cmake_minimum_required(VERSION 3.25)
include("${CMAKE_CURRENT_LIST_DIR}/Sources.cmake")

file(STRINGS "${REGISTERED}" registered)
cpp20_read_unbuilt(unbuilt)

file(GLOB_RECURSE sources RELATIVE "${SOURCE_DIR}"
    "${SOURCE_DIR}/src/*.cpp" "${SOURCE_DIR}/src/*.h" "${SOURCE_DIR}/src/*.ixx"
    "${SOURCE_DIR}/include/*.cpp" "${SOURCE_DIR}/include/*.h" "${SOURCE_DIR}/include/*.ixx"
    "${SOURCE_DIR}/tests/*.cpp" "${SOURCE_DIR}/tests/*.h" "${SOURCE_DIR}/tests/*.ixx"
    "${SOURCE_DIR}/examples/*.cpp" "${SOURCE_DIR}/examples/*.h" "${SOURCE_DIR}/examples/*.ixx")
# The programs in these folders are input for the compiler, not part of it.
list(FILTER sources EXCLUDE REGEX "^tests/(battery|programs|errors|unsupported)/")
if(NOT sources)
    message(FATAL_ERROR "No source files in ${SOURCE_DIR}")
endif()

foreach(regex IN LISTS unbuilt)
    list(FILTER sources EXCLUDE REGEX "${regex}")
endforeach()
list(REMOVE_ITEM sources ${registered})

if(sources)
    list(JOIN sources "\n  " names)
    message(FATAL_ERROR "Neither compiled nor listed in cmake/unbuilt.txt:\n  ${names}\n"
        "Add each file to a cpp20_add_module() or cpp20_add_test() call.")
endif()
