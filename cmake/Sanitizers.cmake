# For the whole build, GoogleTest included if it is built here: with only part of a
# program instrumented, AddressSanitizer misses errors and, with some standard
# libraries, gives false alarms.
if(CPP20_COMPILER_SANITIZE)
    if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
        message(FATAL_ERROR "CPP20_COMPILER_SANITIZE only works on Linux")
    endif()
    add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all
        -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
    # Counts what runs, in every library, so that the fuzz targets can tell which inputs take
    # them to somewhere new.
    if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        add_compile_options(-fsanitize=fuzzer-no-link)
    endif()
endif()
