#pragma once

#include <compiler/frontend/lexer/Token.h>

namespace cpp20::compiler::frontend {

// Where the parser gets its tokens, one by one: a file, or what a preprocessor makes of it.
class TokenSource {
public:
    TokenSource() = default;
    TokenSource(const TokenSource&) = delete;
    TokenSource& operator=(const TokenSource&) = delete;
    virtual ~TokenSource() = default;

    // After the last one comes EndOfFile, as many times as somebody asks.
    virtual Token next() = 0;
};

}  // namespace cpp20::compiler::frontend
