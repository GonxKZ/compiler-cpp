#include "Features.h"

namespace cpp20::compiler::frontend {

std::string_view featureOf(TokenKind kind) {
    switch (kind) {
        // Never, or in level 2
        case TokenKind::Alignas:
        case TokenKind::Alignof:
            return "alineación a medida";
        case TokenKind::Asm:
            return "ensamblador en línea";
        case TokenKind::Auto:
            return "auto";
        case TokenKind::Char8:
        case TokenKind::Char16:
        case TokenKind::Char32:
        case TokenKind::WChar:
            return "caracteres anchos";
        case TokenKind::Class:
        case TokenKind::Explicit:
        case TokenKind::Friend:
        case TokenKind::Mutable:
        case TokenKind::Private:
        case TokenKind::Protected:
        case TokenKind::Public:
        case TokenKind::This:
            return "clases con métodos";
        case TokenKind::Concept:
        case TokenKind::Requires:
            return "conceptos";
        case TokenKind::Consteval:
            return "funciones constexpr";
        case TokenKind::Constexpr:
        case TokenKind::Constinit:
            return "variables constexpr";
        case TokenKind::CoAwait:
        case TokenKind::CoReturn:
        case TokenKind::CoYield:
            return "corrutinas";
        case TokenKind::Decltype:
            return "decltype";
        case TokenKind::Delete:
        case TokenKind::New:
            return "new y delete";
        case TokenKind::Double:
        case TokenKind::Float:
            return "coma flotante";
        case TokenKind::DynamicCast:
        case TokenKind::Typeid:
            return "información de tipos";
        case TokenKind::Enum:
            return "enumeraciones";
        case TokenKind::Export:
            return "módulos";
        case TokenKind::Goto:
            return "goto";
        case TokenKind::Inline:
            return "funciones inline";
        case TokenKind::Namespace:
        case TokenKind::ScopeResolution:
            return "espacios de nombres";
        case TokenKind::Catch:
        case TokenKind::Noexcept:
        case TokenKind::Throw:
        case TokenKind::Try:
            return "excepciones";
        case TokenKind::Operator:
            return "sobrecarga de operadores";
        case TokenKind::Spaceship:
            return "operador <=>";
        case TokenKind::StaticAssert:
            return "static_assert";
        case TokenKind::Struct:
            return "estructuras";
        case TokenKind::Case:
        case TokenKind::Default:
        case TokenKind::Switch:
            return "switch";
        case TokenKind::Template:
        case TokenKind::Typename:
            return "plantillas";
        case TokenKind::ThreadLocal:
            return "variables de hilo";
        case TokenKind::Typedef:
        case TokenKind::Using:
            return "alias de tipos";
        case TokenKind::Union:
            return "uniones";
        case TokenKind::Virtual:
            return "herencia";

        // Level 1. These names are not in docs/alcance.md, because they last until the parser
        // knows the whole level.
        case TokenKind::Bool:
        case TokenKind::Char:
        case TokenKind::Const:
        case TokenKind::Long:
        case TokenKind::Short:
        case TokenKind::Signed:
        case TokenKind::Unsigned:
        case TokenKind::Void:
        case TokenKind::Volatile:
            return "tipos distintos de int";
        case TokenKind::Extern:
        case TokenKind::Static:
            return "static y extern";
        case TokenKind::Break:
        case TokenKind::Continue:
        case TokenKind::Do:
        case TokenKind::For:
        case TokenKind::If:
        case TokenKind::While:
            return "sentencias distintas de return";
        case TokenKind::Identifier:
        case TokenKind::ConstCast:
        case TokenKind::ReinterpretCast:
        case TokenKind::Sizeof:
        case TokenKind::StaticCast:
            return "expresiones que no son un literal";
        default:
            return isUnaryOperator(kind) || isBinaryOperator(kind) || kind == TokenKind::Question
                       ? "expresiones que no son un literal"
                       : "";
    }
}

}  // namespace cpp20::compiler::frontend
