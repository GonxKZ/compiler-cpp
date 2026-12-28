# To add tests, create a folder named after the module with a CMakeLists.txt that
# calls cpp20_add_test().
include(GoogleTestDependency)
include(Tests)
cpp20_add_subdirectories()
