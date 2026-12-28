# GoogleTest is the only dependency, and only the tests use it. The one installed
# in the system is used if it brings GoogleMock, and downloaded otherwise.
include(FetchContent)

# Ubuntu keeps GoogleMock in a package of its own, and find_package is happy with the
# other half. The tests link GTest::gmock and nothing else, because in that case
# GTest::gtest is still the installed one.
find_package(GTest 1.14 CONFIG QUIET)
if(GTest_FOUND AND NOT TARGET GTest::gmock)
    set(FETCHCONTENT_TRY_FIND_PACKAGE_MODE NEVER)
endif()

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
