#include <compiler/common/utils/InternalError.h>
#include <compiler/frontend/lexer/Cursor.h>
#include <compiler/frontend/lexer/LexerDiagnostics.h>
#include <compiler/frontend/lexer/Literal.h>
#include <compiler/types/TargetInfo.h>

#include <array>
#include <format>
#include <limits>
#include <string_view>

#include "Characters.h"

namespace cpp20::compiler::frontend {

namespace {

using types::Type;
using types::TypeKind;

struct IntegerSuffix {
    bool isUnsigned = false;
    std::size_t longs = 0;  // 0, 1 for `l` and 2 for `ll`
};

std::optional<IntegerSuffix> readIntegerSuffix(std::string_view text) {
    IntegerSuffix suffix;
    if (text.starts_with('u') || text.starts_with('U')) {
        suffix.isUnsigned = true;
        text.remove_prefix(1);
    } else if (text.ends_with('u') || text.ends_with('U')) {
        suffix.isUnsigned = true;
        text.remove_suffix(1);
    }
    if (!text.empty() && text != "l" && text != "L" && text != "ll" && text != "LL") {
        return std::nullopt;
    }
    suffix.longs = text.size();
    return suffix;
}

// Reads one token.
class LiteralReader {
public:
    LiteralReader(const Token& token, const diagnostics::SourceManager& sources,
                  types::TypeContext& types, diagnostics::DiagnosticEngine& diagnostics)
        : token_(token),
          cursor_(sources.text(token.location.file).substr(token.location.offset, token.length)),
          types_(types),
          diagnostics_(diagnostics) {}

    std::optional<LiteralValue> readInteger();
    std::optional<LiteralValue> readCharacter();
    // Adds its characters to `bytes`.
    bool readString(std::string& bytes);

    void unsupported(std::string_view feature) {
        diagnostics_.unsupported(NOT_SUPPORTED_BY_LEXER, token_.location, feature);
    }

private:
    // The next character of a string or of a character literal, with its escape if it has one.
    std::optional<char> readCharacterOrEscape();
    std::optional<char> readEscape();
    std::optional<char> readNumericEscape(std::size_t start, unsigned base, int maxDigits);
    bool checkNoSuffix();

    void error(diagnostics::DiagnosticCode code, std::size_t offset, std::string_view message) {
        const auto [file, start] = token_.location;
        diagnostics_.error(code, {file, static_cast<std::uint32_t>(start + offset)}, message);
    }

    const Token& token_;
    Cursor cursor_;
    types::TypeContext& types_;
    diagnostics::DiagnosticEngine& diagnostics_;
};

std::optional<LiteralValue> LiteralReader::readInteger() {
    unsigned base = 10;
    if (cursor_.peek() == '0') {
        Cursor ahead = cursor_;
        ahead.advance();
        const char letter = static_cast<char>(ahead.peek() | 0x20);
        base = letter == 'x' ? 16 : letter == 'b' ? 2 : 8;
        if (base != 8) {
            cursor_ = ahead;
            cursor_.advance();
        }
    }

    constexpr std::uint64_t MAX = std::numeric_limits<std::uint64_t>::max();
    std::uint64_t value = 0;
    bool fits = true;
    bool hasDigits = false;
    for (;;) {
        const std::size_t offset = cursor_.next();
        const bool isSeparator = cursor_.advanceIf('\'');
        const char c = cursor_.peek();
        const bool isDigitHere = isDigit(c) || (base == 16 && isHexDigit(c));
        if (isSeparator && (!hasDigits || !isDigitHere)) {
            error(BAD_NUMBER, offset, "el separador «'» solo puede ir entre dos cifras");
            return std::nullopt;
        }
        if (!isDigitHere) {
            break;
        }
        const unsigned digit = digitValue(c);
        if (digit >= base) {
            error(BAD_NUMBER, cursor_.next(),
                  std::format("la cifra «{}» no existe en base {}", c, base));
            return std::nullopt;
        }
        fits = fits && value <= (MAX - digit) / base;
        value = value * base + digit;
        hasDigits = true;
        cursor_.advance();
    }
    if (!hasDigits) {
        error(BAD_NUMBER, cursor_.next(), "faltan las cifras del número");
        return std::nullopt;
    }

    const std::size_t suffixOffset = cursor_.next();
    std::string text;
    for (; !cursor_.atEnd(); cursor_.advance()) {
        text += cursor_.peek();
    }
    if (text.starts_with('_')) {
        unsupported("literales de usuario");
        return std::nullopt;
    }
    const std::optional<IntegerSuffix> suffix = readIntegerSuffix(text);
    if (!suffix) {
        error(UNKNOWN_SUFFIX, suffixOffset, std::format("sufijo desconocido: «{}»", text));
        return std::nullopt;
    }

    // [lex.icon]/3: the first one where it fits, in this order.
    constexpr std::array CANDIDATES{TypeKind::Int,      TypeKind::UnsignedInt,
                                    TypeKind::Long,     TypeKind::UnsignedLong,
                                    TypeKind::LongLong, TypeKind::UnsignedLongLong};
    for (std::size_t i = suffix->longs * 2; fits && i < CANDIDATES.size(); ++i) {
        const Type* type = types_.builtin(CANDIDATES[i]);
        const bool isSigned = types::TargetInfo::isSigned(type);
        // Only the other bases become unsigned on their own.
        if (isSigned ? suffix->isUnsigned : !suffix->isUnsigned && base == 10) {
            continue;
        }
        const std::uint64_t bits = *types::TargetInfo::sizeOf(type) * 8 - (isSigned ? 1 : 0);
        if (value <= MAX >> (64 - bits)) {
            return LiteralValue{type, value, ""};
        }
    }
    error(NUMBER_TOO_BIG, 0, "el número no cabe en ningún tipo entero");
    return std::nullopt;
}

std::optional<LiteralValue> LiteralReader::readCharacter() {
    if (!cursor_.advanceIf('\'')) {
        unsupported("caracteres anchos");
        return std::nullopt;
    }
    if (cursor_.peek() == '\'') {
        error(BAD_CHARACTER_LITERAL, 0, "falta el carácter entre las comillas");
        return std::nullopt;
    }
    const std::optional<char> character = readCharacterOrEscape();
    if (!character) {
        return std::nullopt;
    }
    if (!cursor_.advanceIf('\'')) {
        error(BAD_CHARACTER_LITERAL, 0,
              "entre las comillas simples solo cabe un carácter de un byte");
        return std::nullopt;
    }
    if (!checkNoSuffix()) {
        return std::nullopt;
    }
    // `char` has a sign in Windows, even if it does not have one where the compiler runs.
    const auto byte = static_cast<unsigned char>(*character);
    const std::int64_t value = byte < 0x80 ? byte : byte - 0x100;
    return LiteralValue{types_.builtin(TypeKind::Char), static_cast<std::uint64_t>(value), ""};
}

bool LiteralReader::readString(std::string& bytes) {
    if (!cursor_.advanceIf('"')) {
        std::string prefix;
        for (; cursor_.peek() != '"'; cursor_.advance()) {
            prefix += cursor_.peek();
        }
        unsupported(prefix.ends_with('R') ? "cadenas crudas" : "caracteres anchos");
        return false;
    }
    while (!cursor_.advanceIf('"')) {
        const std::optional<char> character = readCharacterOrEscape();
        if (!character) {
            return false;
        }
        bytes += *character;
    }
    return checkNoSuffix();
}

std::optional<char> LiteralReader::readCharacterOrEscape() {
    const char c = cursor_.peek();
    if (c == '\\') {
        return readEscape();
    }
    cursor_.advance();
    return c;
}

std::optional<char> LiteralReader::readEscape() {
    constexpr std::string_view LETTERS = "'\"?\\abfnrtv";
    constexpr std::string_view VALUES = "'\"?\\\a\b\f\n\r\t\v";

    const std::size_t start = cursor_.next();
    cursor_.advance();
    const char c = cursor_.peek();
    if (const std::size_t i = LETTERS.find(c); i != std::string_view::npos) {
        cursor_.advance();
        return VALUES[i];
    }
    if (isDigit(c) && c < '8') {
        return readNumericEscape(start, 8, 3);
    }
    if (c == 'x') {
        cursor_.advance();
        return readNumericEscape(start, 16, std::numeric_limits<int>::max());
    }
    if (c == 'u' || c == 'U') {
        diagnostics_.unsupported(
            NOT_SUPPORTED_BY_LEXER,
            {token_.location.file, static_cast<std::uint32_t>(token_.location.offset + start)},
            "escapes \\u y \\U");
        return std::nullopt;
    }
    error(BAD_ESCAPE, start, std::format("escape desconocido: «\\{}»", c));
    return std::nullopt;
}

std::optional<char> LiteralReader::readNumericEscape(std::size_t start, unsigned base,
                                                     int maxDigits) {
    unsigned value = 0;
    int digits = 0;
    while (digits < maxDigits && isHexDigit(cursor_.peek()) && digitValue(cursor_.peek()) < base) {
        // Once it is too big it stays so, however many digits follow.
        value = value > 0xFF ? value : value * base + digitValue(cursor_.peek());
        ++digits;
        cursor_.advance();
    }
    if (digits == 0) {
        error(BAD_ESCAPE, start, "faltan las cifras del escape «\\x»");
        return std::nullopt;
    }
    if (value > 0xFF) {
        error(BAD_ESCAPE, start, "el escape pasa de 255 y no cabe en un «char»");
        return std::nullopt;
    }
    return static_cast<char>(value);
}

bool LiteralReader::checkNoSuffix() {
    if (!cursor_.atEnd()) {
        unsupported("literales de usuario");
        return false;
    }
    return true;
}

}  // namespace

std::optional<LiteralValue> readLiteral(std::span<const Token> tokens,
                                        const diagnostics::SourceManager& sources,
                                        types::TypeContext& types,
                                        diagnostics::DiagnosticEngine& diagnostics) {
    for (const Token& token : tokens) {
        if (token.isMalformed) {
            return std::nullopt;
        }
    }

    LiteralReader first(tokens[0], sources, types, diagnostics);
    switch (tokens[0].kind) {
        case TokenKind::IntegerLiteral:
            return first.readInteger();
        case TokenKind::FloatingLiteral:
            first.unsupported("coma flotante");
            return std::nullopt;
        case TokenKind::CharacterLiteral:
            return first.readCharacter();
        case TokenKind::StringLiteral: {
            LiteralValue value;
            for (const Token& token : tokens) {
                if (!LiteralReader(token, sources, types, diagnostics).readString(value.bytes)) {
                    return std::nullopt;
                }
            }
            value.bytes += '\0';
            const Type* character = types.qualified(types.builtin(TypeKind::Char), true, false);
            value.type = types.arrayOf(character, value.bytes.size());
            return value;
        }
        case TokenKind::True:
        case TokenKind::False:
            return LiteralValue{types.builtin(TypeKind::Bool),
                                tokens[0].kind == TokenKind::True ? 1U : 0U, ""};
        case TokenKind::Nullptr:
            return LiteralValue{types.builtin(TypeKind::NullPtr), 0, ""};
        default:
            throw utils::InternalError("esto no es un literal: " + describe(tokens[0].kind));
    }
}

}  // namespace cpp20::compiler::frontend
