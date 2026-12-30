configure_file(Version.h.in Version.h @ONLY)

# Every module, also the ones that no phase uses yet. That way, each phase can start to use one
# without a change in this file.
cpp20_add_module(driver
    SOURCES
        CommandLine.cpp
        CompilerDriver.cpp
        Terminal.cpp
        Terminal.h
        phases/Analyze.cpp
        phases/Generate.cpp
        phases/Link.cpp
        phases/Preprocess.cpp
    HEADERS
        CommandLine.h
        CompilerDriver.h
        CompilerOptions.h
        DriverDiagnostics.h
        ExitCode.h
        Phases.h
        Session.h
    DEPENDS
        abi
        ast
        codegen
        coff
        diagnostics
        frame
        ir
        lexer
        lowering
        machine
        mangling
        parser
        preprocessor
        semantic
        symbols
        types
        unwind
        utils
)
target_include_directories(cpp20-compiler-driver PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

add_executable(cpp20-compiler main.cpp)
target_link_libraries(cpp20-compiler PRIVATE cpp20-compiler::driver)
set_target_properties(cpp20-compiler PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")
cpp20_enable_warnings(cpp20-compiler)
cpp20_register_sources(main.cpp)
install(TARGETS cpp20-compiler)
