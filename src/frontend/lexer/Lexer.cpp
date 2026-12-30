#include <compiler/common/utils/Utf8.h>
#include <compiler/frontend/lexer/Lexer.h>
#include <compiler/frontend/lexer/LexerDiagnostics.h>

#include <algorithm>
#include <format>
#include <string>

#include "Characters.h"

namespace cpp20::compiler::frontend {

Token Lexer::next() {
    for (;;) {
        skipSpace();

        cursor_.startToken();
        const std::size_t start = cursor_.next();
        Token token{.startsLine = startsLine_,
                    .followsSpace = followsSpace_,
                    .location = locationOf(start),
                    .usedAt = locationOf(start)};
        startsLine_ = false;
        followsSpace_ = false;
        if (cursor_.atEnd()) {
            return token;
        }
        if (!scan(token)) {
            continue;
        }

        // Until the preprocessor arrives.
        if (token.kind == TokenKind::Hash && token.startsLine) {
            diagnostics_.unsupported(NOT_SUPPORTED_BY_LEXER, token.location,
                                     "directivas del preprocesador");
            skipLine();
            continue;
        }

        token.length = static_cast<std::uint32_t>(cursor_.end() - start);
        token.hasSplices = cursor_.hasJumped();
        return token;
    }
}

void Lexer::skipSpace() {
    for (;;) {
        const char c = cursor_.peek();
        if (isNewline(c)) {
            startsLine_ = true;
            cursor_.advance();
        } else if (c == ' ' || c == '\t' || c == '\v' || c == '\f') {
            cursor_.advance();
        } else if (!skipComment()) {
            return;
        }
        followsSpace_ = true;
    }
}

bool Lexer::skipComment() {
    Cursor ahead = cursor_;
    if (!ahead.advanceIf('/')) {
        return false;
    }
    if (ahead.advanceIf('/')) {
        while (!ahead.atEnd() && !isNewline(ahead.peek())) {
            ahead.advance();
        }
    } else if (ahead.advanceIf('*')) {
        bool isClosed = false;
        while (!isClosed && !ahead.atEnd()) {
            const bool isStar = ahead.peek() == '*';
            ahead.advance();
            isClosed = isStar && ahead.advanceIf('/');
        }
        if (!isClosed) {
            diagnostics_.error(UNTERMINATED_COMMENT, locationOf(cursor_.next()),
                               "comentario sin cerrar");
        }
    } else {
        return false;
    }
    cursor_ = ahead;
    return true;
}

void Lexer::skipLine() {
    while (!cursor_.atEnd() && !isNewline(cursor_.peek())) {
        // A comment can end in another line.
        if (!skipComment()) {
            cursor_.advance();
        }
    }
}

bool Lexer::scan(Token& token) {
    const char c = cursor_.peek();
    Cursor ahead = cursor_;
    ahead.advance();
    if (isDigit(c) || (c == '.' && isDigit(ahead.peek()))) {
        scanNumber(token);
        return true;
    }
    if (isNameStart(c) || !isAscii(c)) {
        scanWord(token);
        return true;
    }
    if (c == '"' || c == '\'') {
        scanQuoted(token);
        return true;
    }
    if (scanPunctuator(token)) {
        return true;
    }
    skipUnknownCharacter();
    return false;
}

void Lexer::scanWord(Token& token) {
    std::string word;
    while (isNamePart(cursor_.peek()) || !isAscii(cursor_.peek())) {
        if (isAscii(cursor_.peek())) {
            word += cursor_.peek();
            cursor_.advance();
            continue;
        }
        // One error for each word is enough, and the rest of the word goes with it: otherwise
        // `año` would be two names.
        if (token.isMalformed) {
            cursor_.advance();
        } else {
            token.isMalformed = true;
            skipUnknownCharacter();
        }
    }

    token.kind = TokenKind::Identifier;
    if (token.isMalformed) {
        return;
    }
    const bool isRaw = word.ends_with('R');
    const std::string_view encoding =
        std::string_view(word).substr(0, word.size() - (isRaw ? 1 : 0));
    const bool isPrefix = encoding.empty() || encoding == "L" || encoding == "u" ||
                          encoding == "U" || encoding == "u8";
    if (isPrefix && isRaw && cursor_.peek() == '"') {
        scanRawString(token);
    } else if (isPrefix && !isRaw && (cursor_.peek() == '"' || cursor_.peek() == '\'')) {
        scanQuoted(token);
    } else {
        token.kind = keywordOrIdentifier(word);
    }
}

// [lex.ppnumber]: more than the numbers that exist, so that `1.2.3` is a single mistake.
void Lexer::scanNumber(Token& token) {
    char base = '\0';
    if (cursor_.peek() == '0') {
        Cursor ahead = cursor_;
        ahead.advance();
        const char letter = static_cast<char>(ahead.peek() | 0x20);
        if (letter == 'x' || letter == 'b') {
            base = letter;
            cursor_ = ahead;
            cursor_.advance();
        }
    }

    token.kind = TokenKind::IntegerLiteral;
    bool isSuffix = false;
    char previous = '\0';
    for (;;) {
        const char c = cursor_.peek();
        if (c == '\'') {
            Cursor ahead = cursor_;
            ahead.advance();
            if (!isNamePart(ahead.peek())) {
                break;
            }
        } else if (c == '+' || c == '-') {
            if (previous != 'e' && previous != 'p') {
                break;
            }
        } else if (c != '.' && !isNamePart(c)) {
            break;
        }

        // What comes after the first digits says what the number is.
        const char letter = static_cast<char>(c | 0x20);
        const bool isDigitHere = c == '\'' || isDigit(c) || (base == 'x' && isHexDigit(c));
        if (!isSuffix && !isDigitHere) {
            isSuffix = true;
            const bool isExponent = letter == (base == 'x' ? 'p' : 'e');
            if (base != 'b' && (c == '.' || isExponent)) {
                token.kind = TokenKind::FloatingLiteral;
            }
        }
        previous = letter;
        cursor_.advance();
    }
}

void Lexer::scanQuoted(Token& token) {
    const char quote = cursor_.peek();
    token.kind = quote == '"' ? TokenKind::StringLiteral : TokenKind::CharacterLiteral;
    cursor_.advance();
    while (!cursor_.advanceIf(quote)) {
        cursor_.advanceIf('\\');
        if (cursor_.atEnd() || isNewline(cursor_.peek())) {
            diagnostics_.error(UNTERMINATED_LITERAL, token.location,
                               quote == '"' ? "cadena sin cerrar" : "carácter sin cerrar");
            token.isMalformed = true;
            return;
        }
        cursor_.advance();
    }
    scanLiteralSuffix();
}

// Nothing means anything inside one of these, not even a splice, so it looks at the text itself.
void Lexer::scanRawString(Token& token) {
    constexpr std::size_t LONGEST_DELIMITER = 16;

    token.kind = TokenKind::StringLiteral;
    const std::size_t quote = cursor_.next();
    const std::size_t open = text_.find_first_of("()\\ \t\v\f\r\n\"", quote + 1);
    if (open == std::string_view::npos || text_[open] != '(' ||
        open - quote - 1 > LONGEST_DELIMITER) {
        diagnostics_.error(
            BAD_RAW_DELIMITER, locationOf(quote),
            "una cadena cruda empieza con comillas, hasta 16 caracteres sin espacios "
            "ni «\\» y un paréntesis");
        token.isMalformed = true;
        skipLine();
        return;
    }

    const std::string end = std::format("){}\"", text_.substr(quote + 1, open - quote - 1));
    const std::size_t close = text_.find(end, open);
    if (close == std::string_view::npos) {
        diagnostics_.error(UNTERMINATED_LITERAL, token.location, "cadena cruda sin cerrar");
        token.isMalformed = true;
        cursor_.jumpTo(text_.size());
        return;
    }
    cursor_.jumpTo(close + end.size());
    scanLiteralSuffix();
}

// Of a literal that the program defines, such as "abc"_name.
void Lexer::scanLiteralSuffix() {
    if (isNameStart(cursor_.peek())) {
        while (isNamePart(cursor_.peek())) {
            cursor_.advance();
        }
    }
}

bool Lexer::scanPunctuator(Token& token) {
    // As long as the longest one, `%:%:`.
    std::string ahead;
    for (Cursor cursor = cursor_; !cursor.atEnd() && ahead.size() < 4; cursor.advance()) {
        ahead += cursor.peek();
    }

    Punctuator punctuator = matchPunctuator(ahead);
    // [lex.pptoken]/3: otherwise `a<::b>` would start with a bracket.
    if (ahead.starts_with("<::") && ahead != "<:::" && ahead != "<::>") {
        punctuator = {TokenKind::Less, 1};
    }
    token.kind = punctuator.kind;
    for (std::size_t i = 0; i < punctuator.length; ++i) {
        cursor_.advance();
    }
    return punctuator.length != 0;
}

void Lexer::skipUnknownCharacter() {
    const std::string_view rest = text_.substr(cursor_.next());
    const std::size_t length = std::max<std::size_t>(utils::decodeUtf8(rest).length, 1);
    diagnostics_.error(UNKNOWN_CHARACTER, locationOf(cursor_.next()),
                       std::format("carácter no admitido fuera de una cadena o un comentario: «{}»",
                                   rest.substr(0, length)));
    for (std::size_t i = 0; i < length; ++i) {
        cursor_.advance();
    }
}

}  // namespace cpp20::compiler::frontend
