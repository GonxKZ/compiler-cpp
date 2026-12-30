cpp20_add_test(semantic
    SOURCES test_semantic_analysis.cpp
    DEPENDS ast lexer parser semantic
)
