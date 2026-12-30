#pragma once

#include <compiler/common/diagnostics/Diagnostic.h>
#include <compiler/common/diagnostics/SourceLocation.h>
#include <compiler/common/diagnostics/SourceManager.h>

#include <cstddef>
#include <iosfwd>
#include <string_view>

namespace cpp20::compiler::diagnostics {

struct DiagnosticOptions {
    std::size_t errorLimit = 20;  // 0 is no limit
    bool color = false;
};

// Writes the errors of a translation unit as they arrive:
//
//   prueba.cpp:3:12: error: «y» no está declarado [E3001]
//       return y;
//              ^
//
// Without a location, the name of the compiler takes the place of the file.
class DiagnosticEngine {
public:
    DiagnosticEngine(const SourceManager& sources, std::ostream& output,
                     DiagnosticOptions options = {})
        : sources_(sources), output_(output), options_(options) {}

    void error(DiagnosticCode code, SourceLocation location, std::string_view message);
    void warning(DiagnosticCode code, SourceLocation location, std::string_view message);
    // More about the error or the warning before it.
    void note(SourceLocation location, std::string_view message);

    // The error for what this version leaves out of C++. `feature` is a name of docs/alcance.md.
    void unsupported(DiagnosticCode code, SourceLocation location, std::string_view feature);

    // Also the ones over the limit, which are not shown.
    std::size_t errorCount() const { return errors_; }
    bool hasErrors() const { return errors_ != 0; }

    // Says how many errors have not been shown. Call it once, at the end.
    void finish();

private:
    enum class Level { Error, Warning, Note };

    void write(Level level, DiagnosticCode code, SourceLocation location, std::string_view message);
    void writeLine(SourceLocation location);

    const SourceManager& sources_;
    std::ostream& output_;
    DiagnosticOptions options_;
    std::size_t errors_ = 0;
    bool lastWasHidden_ = false;
};

}  // namespace cpp20::compiler::diagnostics
