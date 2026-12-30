#include <compiler/frontend/lexer/Cursor.h>
#include <compiler/frontend/lexer/Token.h>

#include <algorithm>
#include <array>

namespace cpp20::compiler::frontend {

namespace {

constexpr auto FIRST_PUNCTUATOR = static_cast<std::size_t>(TokenKind::LeftBrace);
constexpr auto FIRST_KEYWORD = static_cast<std::size_t>(TokenKind::Alignas);
constexpr auto KIND_COUNT = static_cast<std::size_t>(TokenKind::While) + 1;

// In the order of TokenKind. The first ones have no spelling of their own, but a name.
constexpr std::array<std::string_view, KIND_COUNT> SPELLINGS{
    "el final del archivo",
    "un nombre",
    "un número",
    "un número con decimales",
    "un carácter",
    "una cadena",

    "{",
    "}",
    "[",
    "]",
    "(",
    ")",
    ";",
    ":",
    "...",
    "?",
    "::",
    ".",
    ".*",
    "->",
    "->*",
    "~",
    "!",
    "+",
    "-",
    "*",
    "/",
    "%",
    "^",
    "&",
    "|",
    "=",
    "+=",
    "-=",
    "*=",
    "/=",
    "%=",
    "^=",
    "&=",
    "|=",
    "==",
    "!=",
    "<",
    ">",
    "<=",
    ">=",
    "<=>",
    "&&",
    "||",
    "<<",
    ">>",
    "<<=",
    ">>=",
    "++",
    "--",
    ",",
    "#",
    "##",

    "alignas",
    "alignof",
    "asm",
    "auto",
    "bool",
    "break",
    "case",
    "catch",
    "char",
    "char8_t",
    "char16_t",
    "char32_t",
    "class",
    "concept",
    "const",
    "consteval",
    "constexpr",
    "constinit",
    "const_cast",
    "continue",
    "co_await",
    "co_return",
    "co_yield",
    "decltype",
    "default",
    "delete",
    "do",
    "double",
    "dynamic_cast",
    "else",
    "enum",
    "explicit",
    "export",
    "extern",
    "false",
    "float",
    "for",
    "friend",
    "goto",
    "if",
    "inline",
    "int",
    "long",
    "mutable",
    "namespace",
    "new",
    "noexcept",
    "nullptr",
    "operator",
    "private",
    "protected",
    "public",
    "register",
    "reinterpret_cast",
    "requires",
    "return",
    "short",
    "signed",
    "sizeof",
    "static",
    "static_assert",
    "static_cast",
    "struct",
    "switch",
    "template",
    "this",
    "thread_local",
    "throw",
    "true",
    "try",
    "typedef",
    "typeid",
    "typename",
    "union",
    "unsigned",
    "using",
    "virtual",
    "void",
    "volatile",
    "wchar_t",
    "while",
};
static_assert(!SPELLINGS.back().empty(), "a kind has no spelling");

struct Spelling {
    std::string_view text;
    TokenKind kind = TokenKind::EndOfFile;
};

// [lex.digraph]: other ways to write some of them.
constexpr std::array ALTERNATIVE_PUNCTUATORS = std::to_array<Spelling>({
    {"<%", TokenKind::LeftBrace},
    {"%>", TokenKind::RightBrace},
    {"<:", TokenKind::LeftBracket},
    {":>", TokenKind::RightBracket},
    {"%:", TokenKind::Hash},
    {"%:%:", TokenKind::HashHash},
});
constexpr std::array ALTERNATIVE_WORDS = std::to_array<Spelling>({
    {"and", TokenKind::LogicalAnd},
    {"and_eq", TokenKind::AndAssign},
    {"bitand", TokenKind::BitAnd},
    {"bitor", TokenKind::BitOr},
    {"compl", TokenKind::BitNot},
    {"not", TokenKind::LogicalNot},
    {"not_eq", TokenKind::NotEqual},
    {"or", TokenKind::LogicalOr},
    {"or_eq", TokenKind::OrAssign},
    {"xor", TokenKind::BitXor},
    {"xor_eq", TokenKind::XorAssign},
});

// The kinds from `First` to the one before `Last`, and their alternatives.
template <std::size_t First, std::size_t Last, std::size_t Extra>
constexpr auto join(const std::array<Spelling, Extra>& alternatives) {
    std::array<Spelling, Last - First + Extra> all;
    for (std::size_t i = First; i < Last; ++i) {
        all[i - First] = {SPELLINGS[i], static_cast<TokenKind>(i)};
    }
    std::ranges::copy(alternatives, all.begin() + (Last - First));
    return all;
}

// Grouped by their first character and, in each group, the longest first.
constexpr auto PUNCTUATORS = [] {
    auto all = join<FIRST_PUNCTUATOR, FIRST_KEYWORD>(ALTERNATIVE_PUNCTUATORS);
    std::ranges::sort(all, [](const Spelling& a, const Spelling& b) {
        return a.text[0] != b.text[0] ? a.text[0] < b.text[0] : a.text.size() > b.text.size();
    });
    return all;
}();

constexpr auto WORDS = [] {
    auto all = join<FIRST_KEYWORD, KIND_COUNT>(ALTERNATIVE_WORDS);
    std::ranges::sort(all, {}, &Spelling::text);
    return all;
}();

}  // namespace

std::string spelling(const Token& token, const diagnostics::SourceManager& sources) {
    const std::string_view text =
        sources.text(token.location.file).substr(token.location.offset, token.length);
    if (!token.hasSplices) {
        return std::string(text);
    }
    std::string clean;
    for (Cursor cursor(text); !cursor.atEnd(); cursor.advance()) {
        clean += cursor.peek();
    }
    return clean;
}

diagnostics::SourceLocation locationIn(const Token& token, std::size_t offset) {
    if (token.usedAt != token.location) {
        return token.usedAt;
    }
    return {token.usedAt.file, static_cast<std::uint32_t>(token.usedAt.offset + offset)};
}

std::string describe(TokenKind kind) {
    const auto index = static_cast<std::size_t>(kind);
    const std::string text(SPELLINGS.at(index));
    return index < FIRST_PUNCTUATOR ? text : "«" + text + "»";
}

bool isKeyword(TokenKind kind) { return static_cast<std::size_t>(kind) >= FIRST_KEYWORD; }

TokenKind keywordOrIdentifier(std::string_view word) {
    const auto found = std::ranges::lower_bound(WORDS, word, {}, &Spelling::text);
    return found != WORDS.end() && found->text == word ? found->kind : TokenKind::Identifier;
}

Punctuator matchPunctuator(std::string_view text) {
    const auto group = std::ranges::equal_range(
        PUNCTUATORS, text.substr(0, 1), {}, [](const Spelling& s) { return s.text.substr(0, 1); });
    for (const Spelling& candidate : group) {
        if (text.starts_with(candidate.text)) {
            return {candidate.kind, candidate.text.size()};
        }
    }
    return {};
}

int precedence(TokenKind kind) {
    switch (kind) {
        case TokenKind::ScopeResolution:
            return 1;
        case TokenKind::Increment:
        case TokenKind::Decrement:
        case TokenKind::Dot:
        case TokenKind::Arrow:
            return 2;
        case TokenKind::LogicalNot:
        case TokenKind::BitNot:
            return 3;
        case TokenKind::DotStar:
        case TokenKind::ArrowStar:
            return 4;
        case TokenKind::Star:
        case TokenKind::Slash:
        case TokenKind::Percent:
            return 5;
        case TokenKind::Plus:
        case TokenKind::Minus:
            return 6;
        case TokenKind::LeftShift:
        case TokenKind::RightShift:
            return 7;
        case TokenKind::Spaceship:
            return 8;
        case TokenKind::Less:
        case TokenKind::Greater:
        case TokenKind::LessEqual:
        case TokenKind::GreaterEqual:
            return 9;
        case TokenKind::Equal:
        case TokenKind::NotEqual:
            return 10;
        case TokenKind::BitAnd:
            return 11;
        case TokenKind::BitXor:
            return 12;
        case TokenKind::BitOr:
            return 13;
        case TokenKind::LogicalAnd:
            return 14;
        case TokenKind::LogicalOr:
            return 15;
        case TokenKind::Question:
            return 16;
        case TokenKind::Comma:
            return 17;
        default:
            return isAssignmentOperator(kind) ? 16 : 0;
    }
}

bool isUnaryOperator(TokenKind kind) {
    switch (kind) {
        case TokenKind::Plus:
        case TokenKind::Minus:
        case TokenKind::Star:
        case TokenKind::BitAnd:
        case TokenKind::BitNot:
        case TokenKind::LogicalNot:
        case TokenKind::Increment:
        case TokenKind::Decrement:
            return true;
        default:
            return false;
    }
}

bool isBinaryOperator(TokenKind kind) {
    // The conditional operator has three operands.
    return precedence(kind) >= 4 && kind != TokenKind::Question;
}

bool isAssignmentOperator(TokenKind kind) {
    switch (kind) {
        case TokenKind::Assign:
        case TokenKind::PlusAssign:
        case TokenKind::MinusAssign:
        case TokenKind::MulAssign:
        case TokenKind::DivAssign:
        case TokenKind::ModAssign:
        case TokenKind::XorAssign:
        case TokenKind::AndAssign:
        case TokenKind::OrAssign:
        case TokenKind::LeftShiftAssign:
        case TokenKind::RightShiftAssign:
            return true;
        default:
            return false;
    }
}

}  // namespace cpp20::compiler::frontend
