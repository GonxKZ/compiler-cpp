#pragma once

// The functions of <cctype> depend on the language of the system, and fail with a negative char.
namespace cpp20::compiler::frontend {

inline bool isNewline(char c) { return c == '\n' || c == '\r'; }
inline bool isDigit(char c) { return c >= '0' && c <= '9'; }
inline bool isAscii(char c) { return static_cast<unsigned char>(c) < 0x80; }

inline bool isHexDigit(char c) {
    return isDigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}
// Of a digit in any base.
inline unsigned digitValue(char c) {
    return static_cast<unsigned>(isDigit(c) ? c - '0' : (c | 0x20) - 'a' + 10);
}

inline bool isNameStart(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}
inline bool isNamePart(char c) { return isNameStart(c) || isDigit(c); }

}  // namespace cpp20::compiler::frontend
