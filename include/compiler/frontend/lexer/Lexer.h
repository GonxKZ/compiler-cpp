#pragma once

#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/frontend/lexer/Cursor.h>
#include <compiler/frontend/lexer/TokenSource.h>

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace cpp20::compiler::frontend {

// Splits a file into tokens, in a single pass. Comments and white space are not tokens.
class Lexer final : public TokenSource {
public:
    Lexer(diagnostics::FileId file, const diagnostics::SourceManager& sources,
          diagnostics::DiagnosticEngine& diagnostics)
        : file_(file), text_(sources.text(file)), cursor_(text_), diagnostics_(diagnostics) {}

    Token next() override;

private:
    void skipSpace();
    bool skipComment();
    void skipLine();

    // Reads the token that starts at the cursor. False if there is none, and then the character
    // that is there has been skipped with an error.
    bool scan(Token& token);
    void scanWord(Token& token);
    void scanNumber(Token& token);
    void scanQuoted(Token& token);
    void scanRawString(Token& token);
    void scanLiteralSuffix();
    bool scanPunctuator(Token& token);
    void skipUnknownCharacter();

    diagnostics::SourceLocation locationOf(std::size_t offset) const {
        return {file_, static_cast<std::uint32_t>(offset)};
    }

    diagnostics::FileId file_;
    std::string_view text_;
    Cursor cursor_;
    diagnostics::DiagnosticEngine& diagnostics_;
    // About the token that comes.
    bool startsLine_ = true;
    bool followsSpace_ = false;
};

}  // namespace cpp20::compiler::frontend
