#pragma once

#include <compiler/common/diagnostics/SourceLocation.h>
#include <compiler/common/diagnostics/SourceManager.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>

namespace cpp20::compiler::frontend {

// Token.cpp has the spelling of each one, in this same order.
enum class TokenKind : std::uint8_t {
    EndOfFile,
    Identifier,

    // Whatever their prefix is. readLiteral() says what they are worth.
    IntegerLiteral,
    FloatingLiteral,
    CharacterLiteral,
    StringLiteral,

    // Punctuators
    LeftBrace,
    RightBrace,
    LeftBracket,
    RightBracket,
    LeftParen,
    RightParen,
    Semicolon,
    Colon,
    Ellipsis,
    Question,
    ScopeResolution,
    Dot,
    DotStar,
    Arrow,
    ArrowStar,
    BitNot,
    LogicalNot,
    Plus,
    Minus,
    Star,
    Slash,
    Percent,
    BitXor,
    BitAnd,
    BitOr,
    Assign,
    PlusAssign,
    MinusAssign,
    MulAssign,
    DivAssign,
    ModAssign,
    XorAssign,
    AndAssign,
    OrAssign,
    Equal,
    NotEqual,
    Less,
    Greater,
    LessEqual,
    GreaterEqual,
    Spaceship,
    LogicalAnd,
    LogicalOr,
    LeftShift,
    RightShift,
    LeftShiftAssign,
    RightShiftAssign,
    Increment,
    Decrement,
    Comma,
    Hash,
    HashHash,

    // Keywords
    Alignas,
    Alignof,
    Asm,
    Auto,
    Bool,
    Break,
    Case,
    Catch,
    Char,
    Char8,
    Char16,
    Char32,
    Class,
    Concept,
    Const,
    Consteval,
    Constexpr,
    Constinit,
    ConstCast,
    Continue,
    CoAwait,
    CoReturn,
    CoYield,
    Decltype,
    Default,
    Delete,
    Do,
    Double,
    DynamicCast,
    Else,
    Enum,
    Explicit,
    Export,
    Extern,
    False,
    Float,
    For,
    Friend,
    Goto,
    If,
    Inline,
    Int,
    Long,
    Mutable,
    Namespace,
    New,
    Noexcept,
    Nullptr,
    Operator,
    Private,
    Protected,
    Public,
    Register,
    ReinterpretCast,
    Requires,
    Return,
    Short,
    Signed,
    Sizeof,
    Static,
    StaticAssert,
    StaticCast,
    Struct,
    Switch,
    Template,
    This,
    ThreadLocal,
    Throw,
    True,
    Try,
    Typedef,
    Typeid,
    Typename,
    Union,
    Unsigned,
    Using,
    Virtual,
    Void,
    Volatile,
    WChar,
    While,
};

// A piece of the source text. It does not copy the text: spelling() gets it.
struct Token {
    TokenKind kind = TokenKind::EndOfFile;
    bool startsLine : 1 = false;                // only a `#` that does can start a directive
    bool followsSpace : 1 = false;              // or a comment, or the end of a line
    bool hasSplices : 1 = false;                // `\` and the end of a line in the middle of it
    bool isMalformed : 1 = false;               // an error has already said what is wrong with it
    std::uint32_t length = 0;                   // in the file, in bytes
    diagnostics::SourceLocation location = {};  // where it is written
    // Where an error about it goes. The same place, unless a macro brings it to another one.
    diagnostics::SourceLocation usedAt = {};
};
static_assert(sizeof(Token) <= 24 && std::is_trivially_copyable_v<Token>,
              "there are millions of them, and they are passed by value");

// The characters of a token, without its splices.
std::string spelling(const Token& token, const diagnostics::SourceManager& sources);

// Where an error goes if it is `offset` bytes after the start of a token. The text that a macro
// brings is not in the place where the program uses it, so there it is always the start.
diagnostics::SourceLocation locationIn(const Token& token, std::size_t offset);

// How to name a kind in an error: «;», or `un nombre` if it can be written in many ways.
std::string describe(TokenKind kind);

bool isKeyword(TokenKind kind);

// The keyword that a word is, or Identifier. `and` and the like are operators. `final`,
// `override`, `import` and `module` are names that only mean something in some places.
TokenKind keywordOrIdentifier(std::string_view word);

struct Punctuator {
    TokenKind kind = TokenKind::EndOfFile;
    std::size_t length = 0;  // 0 if there is none
};
// The longest one that is at the start of a text.
Punctuator matchPunctuator(std::string_view text);

// How tightly an operator binds, with the numbers of cppreference.com: 1 the tightest, 17 the
// comma. 0 if it is not an operator. One that can be unary and binary gives the number of the
// binary one.
int precedence(TokenKind kind);

bool isUnaryOperator(TokenKind kind);
bool isBinaryOperator(TokenKind kind);
bool isAssignmentOperator(TokenKind kind);

}  // namespace cpp20::compiler::frontend
