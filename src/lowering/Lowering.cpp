#include <compiler/backend/mangling/LinkName.h>
#include <compiler/common/utils/InternalError.h>
#include <compiler/ir/IRBuilder.h>
#include <compiler/lowering/Lowering.h>
#include <compiler/lowering/LoweringDiagnostics.h>
#include <compiler/types/TargetInfo.h>

#include <cstdint>
#include <format>
#include <string>
#include <utility>

namespace cpp20::compiler::lowering {

namespace {

ir::IRType irTypeOf(const types::Type* type) {
    switch (types::TargetInfo::sizeOf(type).value_or(0)) {
        case 1:
            return ir::IRType::Int8;
        case 2:
            return ir::IRType::Int16;
        case 4:
            return ir::IRType::Int32;
        case 8:
            return ir::IRType::Int64;
        default:
            throw utils::InternalError("ningún entero ocupa eso: " + type->toString());
    }
}

// The number that a constant is for the program. In the IR, the ones of a type without a sign
// can look negative.
std::int64_t numberIn(const ir::IRValue& constant, const types::Type* type) {
    if (types::TargetInfo::isSigned(type)) {
        return constant.constant;
    }
    switch (constant.type) {
        case ir::IRType::Int8:
            return static_cast<std::uint8_t>(constant.constant);
        case ir::IRType::Int16:
            return static_cast<std::uint16_t>(constant.constant);
        case ir::IRType::Int32:
            return static_cast<std::uint32_t>(constant.constant);
        default:
            return constant.constant;
    }
}

class Lowerer {
public:
    explicit Lowerer(diagnostics::DiagnosticEngine& diagnostics) : diagnostics_(diagnostics) {}

    std::optional<ir::IRModule> lower(const ast::TranslationUnit& unit) {
        for (const ast::Declaration* declaration : unit.declarations) {
            if (!lower(*declaration)) {
                return std::nullopt;
            }
        }
        return std::move(module_);
    }

private:
    // Each one returns false after saying what it cannot translate.
    bool lower(const ast::Declaration& declaration) {
        switch (declaration.kind) {
            case ast::DeclarationKind::Function:
                return lower(static_cast<const ast::Function&>(declaration));
            default:
                return refuse(declaration.range, "esta declaración");
        }
    }

    bool lower(const ast::Function& declaration) {
        const types::Type* result = declaration.type->result();
        if (!result->isInteger()) {
            return refuse({declaration.nameLocation, declaration.range.end},
                          std::format("funciones que devuelven «{}»", result->toString()));
        }
        if (!declaration.type->parameters().empty() || declaration.type->isVariadic()) {
            return refuse({declaration.nameLocation, declaration.range.end},
                          "funciones con parámetros");
        }

        ir::IRFunction& function = module_.functions.emplace_back();
        function.name = backend::mangling::linkName(
            {.name = declaration.name, .namespaces = {}, .type = declaration.type});
        function.result = irTypeOf(result);
        ir::IRBuilder builder(function);
        builder.setBlock(builder.createBlock());
        if (!lower(*declaration.body, builder)) {
            return false;
        }
        if (!builder.isBlockFinished()) {
            // [basic.start.main]/5: the end of main returns 0. In another function, getting
            // there is undefined behaviour, and there is no instruction for that yet.
            if (declaration.name != "main") {
                return refuse({declaration.nameLocation, declaration.range.end},
                              "funciones que acaban sin return");
            }
            builder.createReturn(ir::IRBuilder::createImmediate(0, function.result));
        }
        return true;
    }

    bool lower(const ast::Statement& statement, ir::IRBuilder& builder) {
        if (builder.isBlockFinished()) {
            return true;  // it is after a return, and nothing can jump here
        }
        switch (statement.kind) {
            case ast::StatementKind::Compound:
                for (const ast::Statement* child :
                     static_cast<const ast::Compound&>(statement).body) {
                    if (!lower(*child, builder)) {
                        return false;
                    }
                }
                return true;
            case ast::StatementKind::Return: {
                const std::optional<ir::IRValue> value =
                    lower(*static_cast<const ast::Return&>(statement).value);
                if (value) {
                    builder.createReturn(*value);
                }
                return value.has_value();
            }
            default:
                return refuse(statement.range, "esta sentencia");
        }
    }

    // Nothing after saying what it cannot translate.
    std::optional<ir::IRValue> lower(const ast::Expression& expression) {
        if (!expression.type->isInteger()) {
            refuse(expression.range,
                   std::format("valores de tipo «{}»", expression.type->toString()));
            return std::nullopt;
        }
        switch (expression.kind) {
            case ast::ExpressionKind::Literal:
                return ir::IRBuilder::createImmediate(
                    static_cast<const ast::Literal&>(expression).integer,
                    irTypeOf(expression.type));
            case ast::ExpressionKind::ImplicitConversion: {
                const ast::Expression& operand =
                    *static_cast<const ast::ImplicitConversion&>(expression).operand;
                const std::optional<ir::IRValue> value = lower(operand);
                if (!value) {
                    return std::nullopt;
                }
                // It is always a constant, because nothing else gives a value yet.
                const std::int64_t number = numberIn(*value, operand.type);
                return ir::IRBuilder::createImmediate(
                    expression.type->kind() == types::TypeKind::Bool ? number != 0 : number,
                    irTypeOf(expression.type));
            }
            default:
                refuse(expression.range, "esta expresión");
                return std::nullopt;
        }
    }

    bool refuse(diagnostics::SourceRange range, const std::string& construct) {
        diagnostics_.error(NOT_TRANSLATED_YET, range.begin,
                           "todavía no se genera código para " + construct);
        return false;
    }

    diagnostics::DiagnosticEngine& diagnostics_;
    ir::IRModule module_;
};

}  // namespace

std::optional<ir::IRModule> lower(const ast::TranslationUnit& unit,
                                  diagnostics::DiagnosticEngine& diagnostics) {
    return Lowerer(diagnostics).lower(unit);
}

}  // namespace cpp20::compiler::lowering
