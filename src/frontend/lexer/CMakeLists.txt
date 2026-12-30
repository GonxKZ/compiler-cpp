cpp20_add_module(lexer
    SOURCES Characters.h Lexer.cpp Literal.cpp Token.cpp
    HEADERS Cursor.h Lexer.h LexerDiagnostics.h Literal.h Token.h TokenSource.h
    DEPENDS diagnostics types utils
)
