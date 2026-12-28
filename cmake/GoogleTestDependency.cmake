# GoogleTest is the only dependency, and only the tests use it. The one installed
# in the system is used if it brings GoogleMock, and downloaded otherwise.
include(FetchContent)

# Ubuntu keeps GoogleMock in a package of its own, and find_package is happy with the
# other half. The tests link GTest::gmock and nothing else, because in that case
# GTest::gtest is still the installed one.
#
# 1.17 is the version of Ubuntu 26.04, the oldest one that the CI tries.
find_package(GTest 1.17 CONFIG QUIET)
if(GTest_FOUND AND NOT TARGET GTest::gmock)
    set(FETCHCONTENT_TRY_FIND_PACKAGE_MODE NEVER)
endif()

FetchContent_Declare(googletest
    URL https://github.com/google/googletest/releases/download/v1.18.0/googletest-1.18.0.tar.gz
    URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
    SYSTEM
    FIND_PACKAGE_ARGS 1.17 NAMES GTest
)
set(INSTALL_GTEST OFF)
FetchContent_MakeAvailable(googletest)
