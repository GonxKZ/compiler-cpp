cpp20_add_module(semantic
    SOURCES SemanticAnalysis.cpp
    HEADERS SemanticAnalysis.h SemanticDiagnostics.h
    DEPENDS ast diagnostics lexer symbols types utils
)
