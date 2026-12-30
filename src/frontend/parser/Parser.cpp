#include <compiler/frontend/parser/Parser.h>
#include <compiler/frontend/parser/ParserDiagnostics.h>

#include <cstddef>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "Features.h"

namespace cpp20::compiler::frontend {

namespace {

// The names of featureOf() that only make sense inside a function.
constexpr std::string_view STATEMENTS = "sentencias distintas de return";
constexpr std::string_view EXPRESSIONS = "expresiones que no son un literal";

class Parser {
public:
    Parser(TokenSource& tokens, const diagnostics::SourceManager& sources,
           types::TypeContext& types, diagnostics::DiagnosticEngine& diagnostics)
        : tokens_(tokens), sources_(sources), types_(types), diagnostics_(diagnostics) {
        advance();
    }

    std::unique_ptr<ast::TranslationUnit> parseUnit();

private:
    // Each one returns null after saying what is wrong.
    ast::Declaration* parseDeclaration();
    bool parseParameters();
    ast::Compound* parseCompound();
    ast::Statement* parseStatement();
    ast::Return* parseReturn();
    ast::Expression* parseExpression();
    ast::Expression* parsePrimary();
    ast::Expression* parseParentheses();
    ast::Literal* parseLiteral();

    bool at(TokenKind kind) const { return current_.kind == kind; }
    bool atLiteral() const;
    // The token after the current one.
    const Token& ahead();
    void advance();
    bool expect(TokenKind kind);
    void skip();

    void expected(std::string_view what, diagnostics::SourceLocation location);
    void expected(std::string_view what) { expected(what, current_.usedAt); }
    void unsupported(std::string_view feature, diagnostics::SourceLocation location);
    void unsupported(std::string_view feature) { unsupported(feature, current_.usedAt); }
    // Outside of a function: says that the current token should be something else, or that it
    // starts something that is not supported.
    void reject(std::string_view expectedInstead);

    diagnostics::SourceRange rangeFrom(diagnostics::SourceLocation begin) const {
        return {begin, previousEnd_};
    }

    // Counts one more level while it lives.
    class Level {
    public:
        explicit Level(int& levels) : levels_(levels) { ++levels_; }
        ~Level() { --levels_; }
        Level(const Level&) = delete;
        Level& operator=(const Level&) = delete;

    private:
        int& levels_;
    };
    bool canNest();

    TokenSource& tokens_;
    const diagnostics::SourceManager& sources_;
    types::TypeContext& types_;
    diagnostics::DiagnosticEngine& diagnostics_;
    std::unique_ptr<ast::TranslationUnit> unit_ = std::make_unique<ast::TranslationUnit>();

    Token current_;
    std::optional<Token> ahead_;
    // Of the token before the current one.
    diagnostics::SourceLocation previousEnd_;
    bool previousIsMalformed_ = false;
    // How many tokens have been read, now and in the last error. A second error in the same token
    // would say the same thing.
    std::size_t tokensRead_ = 0;
    std::size_t tokensAtLastError_ = 0;
    int levels_ = 0;
};

std::unique_ptr<ast::TranslationUnit> Parser::parseUnit() {
    while (!at(TokenKind::EndOfFile)) {
        if (at(TokenKind::Semicolon)) {
            advance();  // a declaration that says nothing
        } else if (at(TokenKind::RightBrace)) {
            diagnostics_.error(UNEXPECTED_BRACE, current_.usedAt, "sobra «}»");
            advance();
        } else if (ast::Declaration* declaration = parseDeclaration()) {
            unit_->declarations.push_back(declaration);
        } else {
            skip();
        }
    }
    return std::move(unit_);
}

ast::Declaration* Parser::parseDeclaration() {
    const diagnostics::SourceLocation begin = current_.usedAt;
    if (!at(TokenKind::Int)) {
        const std::string word = at(TokenKind::Identifier) ? spelling(current_, sources_) : "";
        if (word == "module" || word == "import") {
            unsupported("módulos");
        } else if (at(TokenKind::LeftBracket)) {
            unsupported("atributos");
        } else if (at(TokenKind::Constexpr)) {
            // What there is after the type and the name says which of the two it is.
            while (isKeyword(current_.kind) || at(TokenKind::Identifier) || at(TokenKind::Star) ||
                   at(TokenKind::BitAnd) || at(TokenKind::ScopeResolution)) {
                advance();
            }
            unsupported(at(TokenKind::LeftParen) ? "funciones constexpr" : "variables constexpr",
                        begin);
        } else {
            reject("una declaración");
        }
        return nullptr;
    }
    advance();

    const Token name = current_;
    switch (current_.kind) {
        case TokenKind::Identifier:
            break;
        case TokenKind::Star:
            unsupported("tipos distintos de int");
            return nullptr;
        case TokenKind::BitAnd:
            unsupported("referencias");
            return nullptr;
        case TokenKind::LogicalAnd:
            unsupported("referencias a temporales");
            return nullptr;
        case TokenKind::LeftParen:
            unsupported("punteros a función");
            return nullptr;
        default:
            reject("un nombre");
            return nullptr;
    }
    advance();

    switch (current_.kind) {
        case TokenKind::LeftParen:
            break;
        case TokenKind::Assign:
        case TokenKind::Comma:
        case TokenKind::LeftBracket:
        case TokenKind::Semicolon:
            unsupported("variables", name.usedAt);
            return nullptr;
        case TokenKind::LeftBrace:
            unsupported("iniciar con llaves");
            return nullptr;
        default:
            reject("«(»");
            return nullptr;
    }
    if (!parseParameters()) {
        return nullptr;
    }

    switch (current_.kind) {
        case TokenKind::LeftBrace:
            break;
        case TokenKind::Semicolon:
            unsupported("prototipos de función", name.usedAt);
            return nullptr;
        case TokenKind::Arrow:
            unsupported("retorno deducido");
            return nullptr;
        case TokenKind::Noexcept:
        case TokenKind::Requires:
        case TokenKind::Try:
            unsupported(featureOf(current_.kind));
            return nullptr;
        default:
            expected("«{»");
            return nullptr;
    }
    ast::Compound* body = parseCompound();
    if (body == nullptr) {
        return nullptr;
    }
    const types::Type* type =
        types_.function(types_.builtin(types::TypeKind::Int), {}, /*isVariadic=*/false);
    return unit_->create<ast::Function>(rangeFrom(begin), unit_->keep(spelling(name, sources_)),
                                        name.usedAt, type, body);
}

bool Parser::parseParameters() {
    advance();
    const bool isParameter = isKeyword(current_.kind) || at(TokenKind::Identifier) ||
                             at(TokenKind::Ellipsis) || atLiteral();
    if (isParameter) {
        unsupported("parámetros de función");
        return false;
    }
    return expect(TokenKind::RightParen);
}

ast::Compound* Parser::parseCompound() {
    const diagnostics::SourceLocation begin = current_.usedAt;
    advance();
    std::vector<ast::Statement*> body;
    while (!at(TokenKind::RightBrace) && !at(TokenKind::EndOfFile)) {
        if (ast::Statement* statement = parseStatement()) {
            body.push_back(statement);
        } else {
            skip();
        }
    }
    if (!expect(TokenKind::RightBrace)) {
        return nullptr;
    }
    return unit_->create<ast::Compound>(rangeFrom(begin), unit_->keep(body));
}

ast::Statement* Parser::parseStatement() {
    switch (current_.kind) {
        case TokenKind::Return:
            return parseReturn();
        case TokenKind::LeftBrace: {
            if (!canNest()) {
                return nullptr;
            }
            const Level level(levels_);
            return parseCompound();
        }
        case TokenKind::Int:
            unsupported("variables");
            return nullptr;
        case TokenKind::LeftBracket:
            unsupported(ahead().kind == TokenKind::LeftBracket ? "atributos" : "lambdas");
            return nullptr;
        case TokenKind::Identifier:
            unsupported(ahead().kind == TokenKind::Colon             ? "goto"
                        : ahead().kind == TokenKind::ScopeResolution ? "espacios de nombres"
                                                                     : STATEMENTS);
            return nullptr;
        default:
            break;
    }

    const std::string_view feature = featureOf(current_.kind);
    if (feature == EXPRESSIONS || atLiteral() || at(TokenKind::LeftParen) ||
        at(TokenKind::Semicolon)) {
        unsupported(STATEMENTS);
    } else if (feature.empty()) {
        expected("una sentencia");
    } else {
        unsupported(feature);
    }
    return nullptr;
}

ast::Return* Parser::parseReturn() {
    const diagnostics::SourceLocation begin = current_.usedAt;
    advance();
    ast::Expression* value = nullptr;
    if (!at(TokenKind::Semicolon)) {
        value = parseExpression();
        if (value == nullptr) {
            return nullptr;
        }
    }
    if (!at(TokenKind::Semicolon)) {
        // Where it is missing: the next token can be many lines below.
        expected("«;»", previousEnd_);
        // With the rest of the statement in the same line, it is not only the `;`.
        if (!current_.startsLine && !at(TokenKind::RightBrace)) {
            return nullptr;
        }
    } else {
        advance();
    }
    return unit_->create<ast::Return>(rangeFrom(begin), value);
}

ast::Expression* Parser::parseExpression() {
    ast::Expression* expression = parsePrimary();
    if (expression == nullptr) {
        return nullptr;
    }
    switch (current_.kind) {
        case TokenKind::Arrow:
        case TokenKind::Decrement:
        case TokenKind::Dot:
        case TokenKind::Increment:
        case TokenKind::LeftBracket:
        case TokenKind::LeftParen:
        case TokenKind::Question:
            unsupported(EXPRESSIONS);
            return nullptr;
        default:
            break;
    }
    if (isBinaryOperator(current_.kind)) {
        unsupported(featureOf(current_.kind));
        return nullptr;
    }
    return expression;
}

ast::Expression* Parser::parsePrimary() {
    if (atLiteral()) {
        return parseLiteral();
    }
    switch (current_.kind) {
        case TokenKind::LeftParen:
            return parseParentheses();
        case TokenKind::LeftBracket:
            unsupported("lambdas");
            return nullptr;
        case TokenKind::LeftBrace:
            unsupported("iniciar con llaves");
            return nullptr;
        case TokenKind::Int:
            unsupported(EXPRESSIONS);
            return nullptr;
        default:
            break;
    }

    const std::string_view feature = featureOf(current_.kind);
    if (feature.empty() || feature == STATEMENTS) {
        expected("una expresión");
    } else {
        unsupported(feature);
    }
    return nullptr;
}

ast::Expression* Parser::parseParentheses() {
    if (!canNest()) {
        return nullptr;
    }
    const Level level(levels_);
    advance();
    ast::Expression* expression = parseExpression();
    if (expression == nullptr || !expect(TokenKind::RightParen)) {
        return nullptr;
    }
    return expression;
}

ast::Literal* Parser::parseLiteral() {
    const diagnostics::SourceLocation begin = current_.usedAt;
    std::vector<Token> tokens{current_};
    advance();
    while (tokens[0].kind == TokenKind::StringLiteral && at(TokenKind::StringLiteral)) {
        tokens.push_back(current_);
        advance();
    }
    return unit_->create<ast::Literal>(rangeFrom(begin), unit_->keep(tokens));
}

bool Parser::atLiteral() const {
    switch (current_.kind) {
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

const Token& Parser::ahead() {
    if (!ahead_) {
        ahead_ = tokens_.next();
    }
    return *ahead_;
}

void Parser::advance() {
    previousEnd_ = locationIn(current_, current_.length);
    previousIsMalformed_ = current_.isMalformed;
    current_ = ahead_ ? *ahead_ : tokens_.next();
    ahead_.reset();
    ++tokensRead_;
}

bool Parser::expect(TokenKind kind) {
    if (!at(kind)) {
        expected(describe(kind));
        return false;
    }
    advance();
    return true;
}

// Goes to the end of what has the error, which is a `;` or a `}`, without looking at the ones
// that are inside other brackets. It stops before the `}` of the block where the error is.
void Parser::skip() {
    std::vector<TokenKind> open;
    for (;;) {
        bool isEnd = false;
        switch (current_.kind) {
            case TokenKind::EndOfFile:
                return;
            case TokenKind::LeftBrace:
            case TokenKind::LeftBracket:
            case TokenKind::LeftParen:
                open.push_back(current_.kind);
                break;
            case TokenKind::RightBracket:
            case TokenKind::RightParen:
                if (!open.empty() && open.back() != TokenKind::LeftBrace) {
                    open.pop_back();
                }
                break;
            case TokenKind::RightBrace:
                while (!open.empty() && open.back() != TokenKind::LeftBrace) {
                    open.pop_back();
                }
                if (open.empty()) {
                    return;
                }
                open.pop_back();
                isEnd = open.empty();
                break;
            case TokenKind::Semicolon:
                isEnd = open.empty();
                break;
            default:
                break;
        }
        const bool isBrace = at(TokenKind::RightBrace);
        advance();
        if (isEnd) {
            // struct S { … };
            if (isBrace && at(TokenKind::Semicolon)) {
                advance();
            }
            // They belong to the statement before them.
            if (!at(TokenKind::Else) && !at(TokenKind::Catch)) {
                return;
            }
        }
    }
}

bool Parser::canNest() {
    if (levels_ < MAX_NESTING) {
        return true;
    }
    diagnostics_.error(
        TOO_MUCH_NESTING, current_.usedAt,
        std::format("demasiados niveles, uno dentro de otro: el límite es {}", MAX_NESTING));
    return false;
}

void Parser::expected(std::string_view what, diagnostics::SourceLocation location) {
    // A string that is not closed also takes the `;`.
    if (tokensRead_ != tokensAtLastError_ && !previousIsMalformed_) {
        diagnostics_.error(EXPECTED_TOKEN, location, std::format("se esperaba {}", what));
    }
    tokensAtLastError_ = tokensRead_;
}

void Parser::unsupported(std::string_view feature, diagnostics::SourceLocation location) {
    diagnostics_.unsupported(NOT_SUPPORTED_BY_PARSER, location, feature);
    tokensAtLastError_ = tokensRead_;
}

void Parser::reject(std::string_view expectedInstead) {
    const bool saysWhatItIs = isKeyword(current_.kind) || at(TokenKind::ScopeResolution);
    const std::string_view feature = saysWhatItIs ? featureOf(current_.kind) : "";
    if (feature.empty() || feature == STATEMENTS || feature == EXPRESSIONS) {
        expected(expectedInstead);
    } else {
        unsupported(feature);
    }
}

}  // namespace

std::unique_ptr<ast::TranslationUnit> parse(TokenSource& tokens,
                                            const diagnostics::SourceManager& sources,
                                            types::TypeContext& types,
                                            diagnostics::DiagnosticEngine& diagnostics) {
    return Parser(tokens, sources, types, diagnostics).parseUnit();
}

}  // namespace cpp20::compiler::frontend
