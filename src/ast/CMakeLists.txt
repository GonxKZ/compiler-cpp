cpp20_add_module(ast
    SOURCES Dump.cpp
    HEADERS Declaration.h Dump.h Expression.h Statement.h TranslationUnit.h
    DEPENDS diagnostics lexer types utils
)
