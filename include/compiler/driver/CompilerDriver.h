#pragma once

#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <memory>
#include <string>
#include <vector>
#include <filesystem>
#include <cstddef>

namespace cpp20::compiler {

/**
 * @brief Opciones de configuración del compilador
 */
struct CompilerOptions {
    // Fases de compilación
    bool preprocessOnly = false;        // -E: solo preprocesamiento
    bool compileOnly = false;           // -c: compilar a objeto, no linkear
    bool assembleOnly = false;          // -S: generar ensamblador
    bool linkOnly = false;              // Solo linking

    // Salida
    std::filesystem::path outputFile;   // -o: archivo de salida
    bool verbose = false;               // -v: verbose output
    std::string outputFormat;           // Formato de salida (obj, exe, dll)

    // Optimización
    int optimizationLevel = 0;          // -O0, -O1, -O2, -O3
    bool debugInfo = false;             // -g: incluir información de debug
    bool lto = false;                   // -flto: link-time optimization

    // Lenguaje
    std::string standard = "c++20";     // -std=c++20
    bool pedantic = false;              // -pedantic: estrictamente conforme
    bool msExtensions = false;          // -fms-extensions: extensiones MSVC
    bool gnuExtensions = false;         // -fgnu-extensions: extensiones GNU

    // Warnings y diagnósticos
    bool warningsAsErrors = false;      // -Werror
    int warningLevel = 1;               // -W1, -W2, -W3, -W4
    std::vector<std::string> disabledWarnings;  // -Wno-*
    std::vector<std::string> enabledWarnings;   // -W*

    // Preprocesador
    std::vector<std::string> includePaths;     // -I: directorios de include
    std::vector<std::string> defines;          // -D: definiciones de macro
    std::vector<std::string> undefines;        // -U: undefinir macros

    // Linking
    std::vector<std::string> libraryPaths;     // -L: directorios de librerías
    std::vector<std::string> libraries;        // -l: librerías a linkear
    std::string linkerScript;           // -T: script de linker

    // Plataforma específica
    std::string targetTriple = "x86_64-pc-windows-msvc";  // Triple LLVM
    std::string abi = "msvc";             // ABI a usar

    // Avanzado
    size_t maxErrors = 100;             // Máximo número de errores
    std::string saveTemps;              // -save-temps: guardar archivos temporales

    // Ayuda y versión
    bool showHelp = false;              // -h, --help: mostrar ayuda
    bool showVersion = false;           // -V, --version: mostrar versión

    // Archivos de entrada
    std::vector<std::string> inputFiles; // Archivos fuente de entrada
};

/**
 * @brief Código con el que termina el compilador
 */
enum class ExitCode {
    Success = 0,
    InvalidInput = 1,       // Una entrada no se puede leer
    InvalidCommand = 2,     // La orden está mal escrita
    CannotFinish = 3        // Falta una fase o ha habido un error interno
};

/**
 * @brief Driver principal del compilador
 *
 * Lee la línea de órdenes, carga los archivos de entrada y dice qué fase falta
 * para terminar. Todavía no hay ninguna conectada.
 */
class CompilerDriver {
public:
    CompilerDriver();
    ~CompilerDriver();

    /**
     * @brief Ejecuta el compilador con los argumentos dados
     * @param argc Número de argumentos
     * @param argv Array de argumentos
     * @return Uno de los valores de ExitCode
     */
    int run(int argc, char* argv[]);

private:
    // Componentes principales
    std::shared_ptr<diagnostics::SourceManager> sourceManager_;
    std::shared_ptr<diagnostics::DiagnosticEngine> diagnosticEngine_;

    ExitCode compile(const CompilerOptions& options);
};

} // namespace cpp20::compiler
