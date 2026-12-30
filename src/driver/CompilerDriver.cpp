/**
 * @file CompilerDriver.cpp
 * @brief Implementación del CompilerDriver
 */

#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/driver/CommandLineParser.h>
#include <compiler/driver/CompilerDriver.h>

#include <iostream>

namespace cpp20::compiler {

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
    diagnostics::SourceManager sources;
    for (const auto& inputFile : options.inputFiles) {
        const diagnostics::SourceManager::LoadResult loaded = sources.load(inputFile);
        if (loaded.file == 0) {
            std::cerr << "Error: no se pudo cargar el archivo '" << inputFile << "'\n";
            return ExitCode::InvalidInput;
        }

        if (options.verbose) {
            std::cout << "Cargado: " << sources.name(loaded.file) << " ("
                      << sources.text(loaded.file).size() << " bytes)\n";
        }
    }

    const char* missing = options.preprocessOnly ? "preprocesar (-E)"
                          : options.compileOnly  ? "compilar (-c)"
                                                 : "compilar ni enlazar";
    std::cerr << "Error: este compilador todavía no sabe " << missing << '\n';
    return ExitCode::CannotFinish;
}

}  // namespace cpp20::compiler
