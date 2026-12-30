#include <compiler/driver/Phases.h>
#include <compiler/frontend/parser/Parser.h>
#include <compiler/semantic/SemanticAnalysis.h>

namespace cpp20::compiler::driver {

std::unique_ptr<ast::TranslationUnit> analyze(frontend::TokenSource& tokens, Session& session) {
    std::unique_ptr<ast::TranslationUnit> unit =
        frontend::parse(tokens, session.sources, session.types, session.diagnostics);
    // Without what the parser has rejected, the tree would bring errors that make no sense.
    if (!session.diagnostics.hasErrors()) {
        semantic::analyze(*unit, session.sources, session.types, session.diagnostics);
    }
    if (session.diagnostics.hasErrors()) {
        unit.reset();
    }
    return unit;
}

}  // namespace cpp20::compiler::driver
