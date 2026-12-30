#include <compiler/driver/DriverDiagnostics.h>
#include <compiler/driver/Phases.h>
#include <compiler/frontend/lexer/Lexer.h>

namespace cpp20::compiler::driver {

std::unique_ptr<frontend::TokenSource> openUnit(Session& session, diagnostics::FileId file) {
    // There is no preprocessor yet: the lexer rejects the directives.
    return std::make_unique<frontend::Lexer>(file, session.sources, session.diagnostics);
}

ExitCode preprocess(Session& session, diagnostics::FileId /*file*/) {
    session.diagnostics.error(MISSING_PHASE, {},
                              "este compilador todavía no sabe preprocesar («-E»)");
    return ExitCode::CannotFinish;
}

}  // namespace cpp20::compiler::driver
