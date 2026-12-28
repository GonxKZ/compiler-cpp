configure_file(Version.h.in Version.h @ONLY)

cpp20_add_module(driver
    SOURCES CommandLineParser.cpp CompilerDriver.cpp
    HEADERS CommandLineParser.h CompilerDriver.h
    DEPENDS diagnostics
)
target_include_directories(cpp20-compiler-driver PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

add_executable(cpp20-compiler main.cpp)
target_link_libraries(cpp20-compiler PRIVATE cpp20-compiler::driver)
set_target_properties(cpp20-compiler PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")
cpp20_enable_warnings(cpp20-compiler)
cpp20_register_sources(main.cpp)
install(TARGETS cpp20-compiler)
