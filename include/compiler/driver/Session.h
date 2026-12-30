#pragma once

#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/driver/CompilerOptions.h>
#include <compiler/types/TypeContext.h>

#include <iosfwd>
#include <utility>

namespace cpp20::compiler::driver {

// What the phases share while they compile a file.
struct Session {
    Session(CompilerOptions theOptions, std::ostream& theOutput, std::ostream& errors,
            bool hasColor = false)
        : options(std::move(theOptions)),
          output(theOutput),
          diagnostics(sources, errors, {.color = hasColor}) {}
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

    CompilerOptions options;
    std::ostream& output;  // only for what the command asks for
    diagnostics::SourceManager sources;
    diagnostics::DiagnosticEngine diagnostics;
    types::TypeContext types;
};

}  // namespace cpp20::compiler::driver
