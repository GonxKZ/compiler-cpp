/**
 * @file CompilerDriver.cpp
 * @brief Implementación del CompilerDriver
 */

#include <compiler/driver/CompilerDriver.h>
#include <compiler/driver/CommandLineParser.h>
#include <iostream>

namespace cpp20::compiler {

CompilerDriver::CompilerDriver()
    : sourceManager_(std::make_shared<diagnostics::SourceManager>()),
      diagnosticEngine_(std::make_shared<diagnostics::DiagnosticEngine>(sourceManager_)) {
}

CompilerDriver::~CompilerDriver() = default;

int CompilerDriver::run(int argc, char* argv[]) {
    CompilerOptions options;
    CommandLineParser parser;
    ExitCode result = ExitCode::Success;

    if (!parser.parse(argc, argv, options)) {
        result = ExitCode::InvalidCommand;
    } else if (options.showHelp) {
        parser.showHelp();
    } else if (options.showVersion) {
        parser.showVersion();
    } else {
        result = compile(options);
    }

    return static_cast<int>(result);
}

ExitCode CompilerDriver::compile(const CompilerOptions& options) {
    for (const auto& inputFile : options.inputFiles) {
        const uint32_t fileId = sourceManager_->loadFile(inputFile);
        if (fileId == 0) {
            std::cerr << "Error: no se pudo cargar el archivo '" << inputFile << "'\n";
            return ExitCode::InvalidInput;
        }

        if (options.verbose) {
            const auto* file = sourceManager_->getFile(fileId);
            std::cout << "Cargado: " << file->displayName
                      << " (" << file->fileSize << " bytes)\n";
        }
    }

    const char* missing = options.preprocessOnly ? "preprocesar (-E)"
                        : options.compileOnly    ? "compilar (-c)"
                                                 : "compilar ni enlazar";
    std::cerr << "Error: este compilador todavía no sabe " << missing << '\n';
    return ExitCode::CannotFinish;
}

} // namespace cpp20::compiler
