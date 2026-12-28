# Test planted.current. Fails if the text that an entry of
# tests/<module>/planted_errors.json replaces is not in its file exactly once, so
# that whoever edits one of those lines updates the entry too.
#
# SOURCE_DIR: root of the repository.

cmake_minimum_required(VERSION 3.25)

file(GLOB lists "${SOURCE_DIR}/tests/*/planted_errors.json")
if(NOT lists)
    message(FATAL_ERROR "There is no tests/<module>/planted_errors.json")
endif()

foreach(list IN LISTS lists)
    cmake_path(RELATIVE_PATH list BASE_DIRECTORY "${SOURCE_DIR}" OUTPUT_VARIABLE list_name)
    file(READ "${list}" entries)
    string(JSON count LENGTH "${entries}")
    math(EXPR last "${count} - 1")
    foreach(index RANGE ${last})
        string(JSON name GET "${entries}" ${index} name)
        string(JSON file GET "${entries}" ${index} file)
        string(JSON search GET "${entries}" ${index} search)

        set(text "")
        if(EXISTS "${SOURCE_DIR}/${file}")
            file(READ "${SOURCE_DIR}/${file}" text)
        endif()
        string(FIND "${text}" "${search}" first)
        string(FIND "${text}" "${search}" last_match REVERSE)
        if(first EQUAL -1 OR NOT first EQUAL last_match)
            message(SEND_ERROR "${list_name}: update the entry \"${name}\". "
                "This text must appear exactly once in ${file}:\n  ${search}")
        endif()
    endforeach()
endforeach()
