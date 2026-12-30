#include <compiler/ast/Dump.h>
#include <compiler/common/utils/InternalError.h>
#include <compiler/types/TargetInfo.h>

#include <cstddef>
#include <cstdint>
#include <format>
#include <ostream>
#include <string>

namespace cpp20::compiler::ast {

namespace {

class Dumper {
public:
    Dumper(const diagnostics::SourceManager& sources, std::ostream& output)
        : sources_(sources), output_(output) {}

    void write(const TranslationUnit& unit) {
        output_ << "TranslationUnit\n";
        for (const Declaration* declaration : unit.declarations) {
            write(*declaration);
        }
    }

private:
    void write(const Declaration& declaration) {
        switch (declaration.kind) {
            case DeclarationKind::Function: {
                const auto& function = static_cast<const Function&>(declaration);
                writeLine(std::format("Function {} «{}»", function.name, function.type->toString()),
                          function.range);
                writeInside(*function.body);
                return;
            }
            default:
                throw utils::InternalError("el volcado del árbol no conoce esa declaración");
        }
    }

    void write(const Statement& statement) {
        switch (statement.kind) {
            case StatementKind::Compound:
                writeLine("Compound", statement.range);
                for (const Statement* child : static_cast<const Compound&>(statement).body) {
                    writeInside(*child);
                }
                return;
            case StatementKind::Return: {
                writeLine("Return", statement.range);
                const Expression* value = static_cast<const Return&>(statement).value;
                if (value != nullptr) {
                    writeInside(*value);
                }
                return;
            }
            default:
                throw utils::InternalError("el volcado del árbol no conoce esa sentencia");
        }
    }

    void write(const Expression& expression) {
        const std::string type =
            expression.type == nullptr ? "" : std::format(" «{}»", expression.type->toString());
        switch (expression.kind) {
            case ExpressionKind::Literal: {
                const auto& literal = static_cast<const Literal&>(expression);
                writeLine("Literal " + valueOf(literal) + type, literal.range);
                return;
            }
            case ExpressionKind::ImplicitConversion:
                writeLine("ImplicitConversion" + type, expression.range);
                writeInside(*static_cast<const ImplicitConversion&>(expression).operand);
                return;
            default:
                throw utils::InternalError("el volcado del árbol no conoce esa expresión");
        }
    }

    // The value of a number, once there is one, and what the program says in the other cases.
    std::string valueOf(const Literal& literal) const {
        if (literal.type != nullptr && literal.type->isInteger()) {
            return types::TargetInfo::isSigned(literal.type)
                       ? std::to_string(static_cast<std::int64_t>(literal.integer))
                       : std::to_string(literal.integer);
        }
        std::string text;
        for (const frontend::Token& token : literal.tokens) {
            text += (text.empty() ? "" : " ") + spelling(token, sources_);
        }
        return text;
    }

    template <typename Node>
    void writeInside(const Node& node) {
        ++depth_;
        write(node);
        --depth_;
    }

    void writeLine(const std::string& text, diagnostics::SourceRange range) {
        const auto [line, column] = sources_.position(range.begin);
        const auto [endLine, endColumn] = sources_.position(range.end);
        output_ << std::string(depth_ * 2, ' ') << text
                << std::format(" <{}:{}:{}-{}:{}>\n", sources_.name(range.begin.file), line, column,
                               endLine, endColumn);
    }

    const diagnostics::SourceManager& sources_;
    std::ostream& output_;
    std::size_t depth_ = 1;
};

}  // namespace

void dump(const TranslationUnit& unit, const diagnostics::SourceManager& sources,
          std::ostream& output) {
    Dumper(sources, output).write(unit);
}

}  // namespace cpp20::compiler::ast
