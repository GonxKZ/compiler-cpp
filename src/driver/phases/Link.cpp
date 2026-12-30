#include <compiler/driver/DriverDiagnostics.h>
#include <compiler/driver/Phases.h>

namespace cpp20::compiler::driver {

ExitCode link(const std::vector<std::uint8_t>& /*object*/, Session& session) {
    session.diagnostics.error(
        MISSING_PHASE, {}, "este compilador todavía no sabe enlazar: con «-c» escribe el objeto");
    return ExitCode::CannotFinish;
}

}  // namespace cpp20::compiler::driver
