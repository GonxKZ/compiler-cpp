cpp20_add_test(lexer
    SOURCES lexing.h test_battery.cpp test_lexer.cpp test_literal.cpp test_token.cpp
    DEPENDS lexer
)
target_compile_definitions(cpp20-compiler-lexer-tests PRIVATE
    SOURCE_DIR="${PROJECT_SOURCE_DIR}")
