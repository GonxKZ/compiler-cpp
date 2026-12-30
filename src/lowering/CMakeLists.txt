cpp20_add_module(lowering
    SOURCES Lowering.cpp
    HEADERS Lowering.h LoweringDiagnostics.h
    DEPENDS ast diagnostics ir mangling types utils
)
