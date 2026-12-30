#include <compiler/common/utils/InternalError.h>
#include <compiler/frontend/lexer/Literal.h>
#include <compiler/semantic/SemanticAnalysis.h>
#include <compiler/semantic/SemanticDiagnostics.h>
#include <compiler/symbols/Scope.h>

#include <format>
#include <optional>

namespace cpp20::compiler::semantic {

namespace {

class Analyzer {
public:
    Analyzer(ast::TranslationUnit& unit, const diagnostics::SourceManager& sources,
             types::TypeContext& types, diagnostics::DiagnosticEngine& diagnostics)
        : unit_(unit), sources_(sources), types_(types), diagnostics_(diagnostics) {}

    void analyze() {
        for (ast::Declaration* declaration : unit_.declarations) {
            analyze(*declaration);
        }
    }

private:
    void analyze(ast::Declaration& declaration) {
        switch (declaration.kind) {
            case ast::DeclarationKind::Function:
                analyze(static_cast<ast::Function&>(declaration));
                return;
            default:
                throw utils::InternalError("la semántica no conoce esa declaración");
        }
    }

    void analyze(ast::Function& function) {
        const symbols::Symbol* previous =
            globals_.declare({function.name, function.type, function.nameLocation});
        if (previous != nullptr) {
            diagnostics_.error(REDEFINITION, function.nameLocation,
                               std::format("«{}» ya está definida", function.name));
            diagnostics_.note(previous->location, "la primera definición es esta");
        }

        function_ = &function;
        const bool returns = analyze(*function.body);
        // [basic.start.main]/5: the end of main returns 0.
        if (!returns && function.name != "main") {
            diagnostics_.unsupported(NOT_SUPPORTED_BY_SEMANTICS, function.nameLocation,
                                     "funciones sin return");
        }
    }

    // Each statement says whether it returns from the function.
    bool analyze(ast::Statement& statement) {
        switch (statement.kind) {
            case ast::StatementKind::Compound: {
                bool returns = false;
                for (ast::Statement* child : static_cast<ast::Compound&>(statement).body) {
                    returns = analyze(*child) || returns;
                }
                return returns;
            }
            case ast::StatementKind::Return:
                analyze(static_cast<ast::Return&>(statement));
                return true;
            default:
                throw utils::InternalError("la semántica no conoce esa sentencia");
        }
    }

    void analyze(ast::Return& statement) {
        const types::Type* result = function_->type->result();
        if (statement.value == nullptr) {
            diagnostics_.error(RETURN_WITHOUT_VALUE, statement.range.begin,
                               std::format("«{}» tiene que devolver un «{}»", function_->name,
                                           result->toString()));
        } else if (analyze(*statement.value)) {
            statement.value = convert(statement.value, result);
        }
    }

    // False if the expression is wrong, and then it has no type.
    bool analyze(ast::Expression& expression) {
        switch (expression.kind) {
            case ast::ExpressionKind::Literal:
                return analyze(static_cast<ast::Literal&>(expression));
            default:  // also a conversion, because only this analysis makes them
                throw utils::InternalError("la semántica no conoce esa expresión");
        }
    }

    bool analyze(ast::Literal& literal) {
        const std::optional<frontend::LiteralValue> value =
            frontend::readLiteral(literal.tokens, sources_, types_, diagnostics_);
        if (!value) {
            return false;
        }
        literal.type = value->type;
        literal.integer = value->integer;
        literal.bytes = unit_.keep(value->bytes);
        return true;
    }

    // The same expression if it already has that type.
    ast::Expression* convert(ast::Expression* expression, const types::Type* target) {
        if (expression->type == target) {
            return expression;
        }
        if (!expression->type->isInteger() || !target->isInteger()) {
            diagnostics_.error(NO_CONVERSION, expression->range.begin,
                               std::format("no se puede convertir «{}» en «{}»",
                                           expression->type->toString(), target->toString()));
            return expression;
        }
        return unit_.create<ast::ImplicitConversion>(expression, target);
    }

    ast::TranslationUnit& unit_;
    const diagnostics::SourceManager& sources_;
    types::TypeContext& types_;
    diagnostics::DiagnosticEngine& diagnostics_;
    symbols::Scope globals_;
    const ast::Function* function_ = nullptr;  // the one where it is
};

}  // namespace

void analyze(ast::TranslationUnit& unit, const diagnostics::SourceManager& sources,
             types::TypeContext& types, diagnostics::DiagnosticEngine& diagnostics) {
    Analyzer(unit, sources, types, diagnostics).analyze();
}

}  // namespace cpp20::compiler::semantic
