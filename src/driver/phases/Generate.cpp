#include <compiler/backend/codegen/CodeGenerator.h>
#include <compiler/backend/coff/ObjectWriter.h>
#include <compiler/common/utils/FileUtils.h>
#include <compiler/driver/DriverDiagnostics.h>
#include <compiler/driver/Phases.h>
#include <compiler/ir/Dump.h>
#include <compiler/lowering/Lowering.h>

#include <format>
#include <string>

namespace cpp20::compiler::driver {

namespace {

ExitCode writeObjectFile(const std::vector<std::uint8_t>& object, Session& session) {
    const std::string problem = utils::writeFile(session.options.output, object);
    if (!problem.empty()) {
        session.diagnostics.error(
            CANNOT_WRITE_OUTPUT, {},
            std::format("no se puede escribir «{}»: {}", session.options.output.string(), problem));
        return ExitCode::CannotFinish;
    }
    return ExitCode::Success;
}

}  // namespace

std::optional<ir::IRModule> lower(const ast::TranslationUnit& unit, Session& session) {
    return lowering::lower(unit, session.diagnostics);
}

ExitCode generate(const ast::TranslationUnit& unit, Session& session) {
    const std::optional<ir::IRModule> module = lower(unit, session);
    if (!module) {
        return ExitCode::CannotFinish;
    }
    if (session.options.action == Action::EmitIR) {
        ir::dump(*module, session.output);
        return ExitCode::Success;
    }
    const std::vector<std::uint8_t> object =
        backend::coff::writeObject(backend::codegen::generate(*module));
    return session.options.action == Action::Compile ? writeObjectFile(object, session)
                                                     : link(object, session);
}

}  // namespace cpp20::compiler::driver
