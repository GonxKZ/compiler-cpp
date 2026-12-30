#pragma once

#include <compiler/frontend/lexer/Token.h>

#include <string_view>

namespace cpp20::compiler::frontend {

// What the program is trying to use when this token is where the parser does not expect it, with
// the name of docs/alcance.md. Empty if the token does not say it.
std::string_view featureOf(TokenKind kind);

}  // namespace cpp20::compiler::frontend
