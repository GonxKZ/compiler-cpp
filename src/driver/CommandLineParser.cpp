/**
 * @file CommandLineParser.cpp
 * @brief Implementación del parser de línea de comandos
 */

#include <compiler/driver/CommandLineParser.h>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>

#include "Version.h"

namespace cpp20::compiler {

namespace {

// Si cada archivo nombra dos veces al siguiente, 31 bastan para leer el último 2^30
// veces. Con este límite también cabe en la pila de Windows, de 1 MB, una cadena de
// archivos que se nombran uno a otro.
constexpr int MAX_RESPONSE_FILES = 200;

}  // namespace

CommandLineParser::CommandLineParser() = default;

bool CommandLineParser::parse(int argc, char* argv[], CompilerOptions& options) {
    openResponseFiles_.clear();
    responseFilesRead_ = 0;

    std::vector<std::string> args;
    for (int i = 1; i < argc; ++i) {
        args.emplace_back(argv[i]);
    }

    return parseArguments(args, options) && validateOptions(options);
}

bool CommandLineParser::parseArguments(const std::vector<std::string>& args,
                                       CompilerOptions& options) {
    for (size_t i = 0; i < args.size(); ++i) {
        const std::string& arg = args[i];

        if (isResponseFile(arg)) {
            if (!parseResponseFile(arg.substr(1), options)) {
                return false;
            }
        } else if (arg == "-o") {
            if (++i == args.size()) {
                std::cerr << "Error: falta un nombre de archivo detrás de '-o'\n";
                return false;
            }
            options.outputFile = args[i];
        } else if (!arg.starts_with('-')) {
            options.inputFiles.push_back(arg);
        } else if (!parseArgument(arg, options)) {
            std::cerr << "Error: argumento desconocido '" << arg << "'\n";
            return false;
        }
    }

    return true;
}

bool CommandLineParser::parseResponseFile(const std::filesystem::path& responseFile,
                                          CompilerOptions& options) {
    // Evitar recursión infinita
    if (std::find(openResponseFiles_.begin(), openResponseFiles_.end(), responseFile) !=
        openResponseFiles_.end()) {
        std::cerr << "Error: el archivo de respuesta " << responseFile
                  << " se incluye a sí mismo\n";
        return false;
    }

    if (++responseFilesRead_ > MAX_RESPONSE_FILES) {
        std::cerr << "Error: la orden lee más de " << MAX_RESPONSE_FILES
                  << " archivos de respuesta\n";
        return false;
    }

    const auto args = readResponseFile(responseFile);
    if (!args) {
        std::cerr << "Error: no se puede leer el archivo de respuesta " << responseFile << '\n';
        return false;
    }

    openResponseFiles_.push_back(responseFile);
    const bool parsed = parseArguments(*args, options);
    openResponseFiles_.pop_back();
    return parsed;
}

bool CommandLineParser::parseArgument(const std::string& arg, CompilerOptions& options) {
    // Primero intentar opciones compuestas (con =)
    if (parseCompoundOption(arg, options)) {
        return true;
    }

    // Luego las que no llevan valor
    if (parseFlag(arg, options)) {
        return true;
    }

    return false;
}

bool CommandLineParser::parseFlag(const std::string& flag, CompilerOptions& options) {
    // === FLAGS SIMPLES ===

    // Ayuda y versión
    if (flag == "-h" || flag == "--help" || flag == "/?") {
        options.showHelp = true;
        return true;
    }

    if (flag == "--version" || flag == "-V") {
        options.showVersion = true;
        return true;
    }

    // Fases de compilación
    if (flag == "-c") {
        options.compileOnly = true;
        return true;
    }

    if (flag == "-S") {
        options.assembleOnly = true;
        return true;
    }

    if (flag == "-E") {
        options.preprocessOnly = true;
        return true;
    }

    // Output y verbose
    if (flag == "-v" || flag == "--verbose") {
        options.verbose = true;
        return true;
    }

    // Debug
    if (flag == "-g" || flag == "-g2" || flag == "-ggdb") {
        options.debugInfo = true;
        return true;
    }

    // Lenguaje
    if (flag == "-pedantic" || flag == "-pedantic-errors") {
        options.pedantic = true;
        if (flag == "-pedantic-errors") {
            options.warningsAsErrors = true;
        }
        return true;
    }

    // Warnings
    if (flag == "-w") {
        options.warningLevel = 0;  // Deshabilitar warnings
        return true;
    }

    if (flag == "-Werror") {
        options.warningsAsErrors = true;
        return true;
    }

    // Optimización
    if (flag == "-O0") {
        options.optimizationLevel = 0;
        return true;
    }

    if (flag == "-O1") {
        options.optimizationLevel = 1;
        return true;
    }

    if (flag == "-O2") {
        options.optimizationLevel = 2;
        return true;
    }

    if (flag == "-O3") {
        options.optimizationLevel = 3;
        return true;
    }

    if (flag == "-Os") {
        options.optimizationLevel = 2;  // Optimize for size
        return true;
    }

    return false;
}

bool CommandLineParser::parseCompoundOption(const std::string& arg, CompilerOptions& options) {
    // Buscar separador '='
    size_t equalPos = arg.find('=');
    std::string option, value;

    if (equalPos != std::string::npos) {
        option = arg.substr(0, equalPos);
        value = arg.substr(equalPos + 1);
    } else {
        option = arg;
        // Para opciones pegadas sin '=', el valor está después del prefijo
    }

    // === OPCIONES CON VALOR COMPUESTO ===

    // Standard
    if (option == "-std") {
        if (!value.empty()) {
            options.standard = value;
            return true;
        }
    }

    // Include paths
    if (option == "-I") {
        if (!value.empty()) {
            options.includePaths.push_back(value);
            return true;
        }
    }

    // Library paths
    if (option == "-L") {
        if (!value.empty()) {
            options.libraryPaths.push_back(value);
            return true;
        }
    }

    // Libraries
    if (option == "-l") {
        if (!value.empty()) {
            options.libraries.push_back(value);
            return true;
        }
    }

    // Defines
    if (option == "-D") {
        if (!value.empty()) {
            options.defines.push_back(value);
            return true;
        }
    }

    // Undefines
    if (option == "-U") {
        if (!value.empty()) {
            options.undefines.push_back(value);
            return true;
        }
    }

    // Output file
    if (option == "-o") {
        if (!value.empty()) {
            options.outputFile = value;
            return true;
        }
    }

    // Warnings
    if (option.substr(0, 2) == "-W") {
        std::string warningSpec = option.substr(2);
        if (!warningSpec.empty()) {
            bool enable = (warningSpec.substr(0, 2) != "no-");
            if (!enable) {
                warningSpec = warningSpec.substr(3);
            }
            parseWarningOption(warningSpec, enable, options);
            return true;
        }
    }

    // === OPCIONES PEGADAS (GCC style) ===

    // Include paths pegadas
    if (option.substr(0, 2) == "-I") {
        std::string path = option.substr(2);
        if (!path.empty()) {
            options.includePaths.push_back(path);
            return true;
        }
    }

    // Defines pegadas
    if (option.substr(0, 2) == "-D") {
        std::string def = option.substr(2);
        if (!def.empty()) {
            options.defines.push_back(def);
            return true;
        }
    }

    // Undefines pegadas
    if (option.substr(0, 2) == "-U") {
        std::string undef = option.substr(2);
        if (!undef.empty()) {
            options.undefines.push_back(undef);
            return true;
        }
    }

    // Libraries pegadas
    if (option.substr(0, 2) == "-l") {
        std::string lib = option.substr(2);
        if (!lib.empty()) {
            options.libraries.push_back(lib);
            return true;
        }
    }

    // Library paths pegadas
    if (option.substr(0, 2) == "-L") {
        std::string path = option.substr(2);
        if (!path.empty()) {
            options.libraryPaths.push_back(path);
            return true;
        }
    }

    return false;
}

void CommandLineParser::parseWarningOption(const std::string& warningSpec, bool enable,
                                           CompilerOptions& options) {
    if (enable) {
        options.enabledWarnings.push_back(warningSpec);
    } else {
        options.disabledWarnings.push_back(warningSpec);
    }
}

bool CommandLineParser::validateOptions(const CompilerOptions& options) const {
    // Validar combinaciones mutuamente exclusivas
    int phaseCount = 0;
    if (options.preprocessOnly) phaseCount++;
    if (options.compileOnly) phaseCount++;
    if (options.assembleOnly) phaseCount++;

    if (phaseCount > 1) {
        std::cerr << "Error: solo se puede especificar una fase de compilación (-E, -S, -c)"
                  << std::endl;
        return false;
    }

    if (options.assembleOnly) {
        std::cerr << "Error: este compilador no escribe ensamblador (-S)" << std::endl;
        return false;
    }

    // Validar standard
    if (options.standard != "c++20" && options.standard != "c++17" && options.standard != "c++14" &&
        options.standard != "c++11") {
        std::cerr << "Error: standard no soportado '" << options.standard << "'" << std::endl;
        return false;
    }

    // Validar archivos de entrada
    if (options.inputFiles.empty() && !options.showHelp && !options.showVersion) {
        std::cerr << "Error: no se especificaron archivos de entrada" << std::endl;
        return false;
    }

    return true;
}

bool CommandLineParser::isResponseFile(const std::string& filename) const {
    return !filename.empty() && filename[0] == '@';
}

std::optional<std::vector<std::string>> CommandLineParser::readResponseFile(
    const std::filesystem::path& responseFile) const {
    std::ifstream file(responseFile);
    if (!file) {
        return std::nullopt;
    }

    std::vector<std::string> args;
    std::string line;
    while (std::getline(file, line)) {
        // Remover comentarios (desde # hasta fin de línea)
        size_t commentPos = line.find('#');
        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }

        // Trim whitespace
        line.erase(line.begin(), std::find_if(line.begin(), line.end(),
                                              [](unsigned char ch) { return !std::isspace(ch); }));
        line.erase(std::find_if(line.rbegin(), line.rend(),
                                [](unsigned char ch) { return !std::isspace(ch); })
                       .base(),
                   line.end());

        if (!line.empty()) {
            // Parsear línea en argumentos (simple split por espacios)
            std::istringstream iss(line);
            std::string arg;
            while (iss >> arg) {
                args.push_back(arg);
            }
        }
    }

    // En Linux una carpeta se abre sin error, y lo que falla es leerla
    if (file.bad()) {
        return std::nullopt;
    }
    return args;
}

void CommandLineParser::showHelp() const {
    std::cout << R"(Uso: cpp20-compiler [opciones] archivos...

Compilador de C++20 para Windows x64. Esta versión lee los archivos, pero todavía
no compila: dice qué fase falta y no escribe nada.

Opciones:
  -h, --help       Muestra esta ayuda
  --version        Muestra la versión
  -v, --verbose    Muestra los archivos que carga
  @<archivo>       Lee más argumentos de un archivo

Sin hacer todavía:
  -E               Solo preprocesa
  -c               Compila sin enlazar
  -o <archivo>     Elige el nombre del archivo de salida

Termina con 1 si no puede leer un archivo de entrada, con 2 si la orden está mal
escrita y con 3 si falta una fase.
)";
}

void CommandLineParser::showVersion() const { std::cout << "cpp20-compiler " << VERSION << '\n'; }

}  // namespace cpp20::compiler
