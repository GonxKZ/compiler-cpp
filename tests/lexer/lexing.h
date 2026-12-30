#pragma once

#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/frontend/lexer/Lexer.h>

#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace cpp20::compiler::frontend {

// The tokens of a text, without EndOfFile, and what the errors say.
struct Lexed {
    explicit Lexed(std::string text) : file(sources.add("a.cpp", std::move(text))) {
        Lexer lexer(file, sources, diagnostics);
        for (Token token = lexer.next(); token.kind != TokenKind::EndOfFile; token = lexer.next()) {
            tokens.push_back(token);
        }
    }

    std::vector<std::string> spellings() const {
        std::vector<std::string> all;
        all.reserve(tokens.size());
        for (const Token& token : tokens) {
            all.push_back(spelling(token, sources));
        }
        return all;
    }

    std::vector<TokenKind> kinds() const {
        std::vector<TokenKind> all;
        all.reserve(tokens.size());
        for (const Token& token : tokens) {
            all.push_back(token.kind);
        }
        return all;
    }

    diagnostics::SourceManager sources;
    std::ostringstream errors;
    diagnostics::DiagnosticEngine diagnostics{sources, errors};
    diagnostics::FileId file;
    std::vector<Token> tokens;
};

}  // namespace cpp20::compiler::frontend
