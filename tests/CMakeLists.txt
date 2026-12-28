# To add tests, create a folder named after the module with a CMakeLists.txt that
# calls cpp20_add_test().
include(GoogleTestDependency)
include(Tests)
cpp20_add_subdirectories()

add_test(NAME planted.current
    COMMAND "${CMAKE_COMMAND}" -D "SOURCE_DIR=${PROJECT_SOURCE_DIR}"
        -P "${PROJECT_SOURCE_DIR}/cmake/CheckPlantedErrors.cmake")
set_tests_properties(planted.current PROPERTIES LABELS unit)
