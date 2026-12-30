cpp20_add_module(parser
    SOURCES Features.cpp Features.h Parser.cpp
    HEADERS Parser.h ParserDiagnostics.h
    DEPENDS ast diagnostics lexer types
)
