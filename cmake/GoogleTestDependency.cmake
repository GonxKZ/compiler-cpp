# GoogleTest is the only dependency, and only the tests use it. The one installed
# in the system is used if there is one, and downloaded otherwise.
include(FetchContent)

FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    URL_HASH SHA256=1f357c27ca988c3f7c6b4bf68a9395005ac6761f034046e9dde0896e3aba00e4
    SYSTEM
    FIND_PACKAGE_ARGS 1.14 NAMES GTest
)
set(INSTALL_GTEST OFF)
# By default GoogleTest picks the static MSVC runtime, and the rest of the build
# uses the dynamic one.
set(gtest_force_shared_crt ON)
FetchContent_MakeAvailable(googletest)

if(TARGET gtest AND CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    # Clang 21 warns about the source of GoogleTest, which is not ours to fix.
    target_compile_options(gtest PRIVATE -w)
endif()
