// Gives the lexer any bytes, as a file can have them. It has to end, with its tokens in order,
// and no literal can bring down whoever reads its value.

#include <compiler/frontend/lexer/Literal.h>
#include <compiler/types/TypeContext.h>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <span>
#include <string>

#include "lexing.h"

using namespace cpp20::compiler::frontend;

namespace {

bool isLiteral(TokenKind kind) {
    switch (kind) {
        case TokenKind::IntegerLiteral:
        case TokenKind::FloatingLiteral:
        case TokenKind::CharacterLiteral:
        case TokenKind::StringLiteral:
        case TokenKind::True:
        case TokenKind::False:
        case TokenKind::Nullptr:
            return true;
        default:
            return false;
    }
}

void require(bool condition) {
    if (!condition) {
        std::abort();
    }
}

}  // namespace

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    Lexed lexed(std::string(data, data + size));
    cpp20::compiler::types::TypeContext types;
    std::size_t end = 0;
    for (const Token& token : lexed.tokens) {
        require(token.location.offset >= end && token.length > 0);
        end = token.location.offset + token.length;
        if (isLiteral(token.kind)) {
            readLiteral(std::span(&token, 1), lexed.sources, types, lexed.diagnostics);
        }
    }
    require(end <= size);
    return 0;
}
