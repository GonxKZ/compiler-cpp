#pragma once

#include <compiler/driver/CompilerDriver.h>

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace cpp20::compiler {

/**
 * @brief Lee la línea de comandos y los archivos de respuesta (@archivo)
 *
 * Todavía no hay ninguna fase que use las opciones de búsqueda, de preprocesador, de
 * warning, de optimización y de debug: se guardan en CompilerOptions y nada más.
 */
class CommandLineParser {
public:
    CommandLineParser();
    ~CommandLineParser() = default;

    /**
     * @brief Parsea los argumentos de línea de comandos
     * @param argc Número de argumentos
     * @param argv Array de argumentos
     * @param options Opciones donde almacenar el resultado
     * @return true si el parseo fue exitoso, false en caso de error
     */
    bool parse(int argc, char* argv[], CompilerOptions& options);

    /**
     * @brief Muestra la ayuda completa del compilador
     */
    void showHelp() const;

    /**
     * @brief Muestra la versión del compilador
     */
    void showVersion() const;

private:
    /**
     * @brief Parsea una lista de argumentos, venga de la orden o de un archivo de respuesta
     *
     * Escribe un solo mensaje si encuentra un error.
     */
    bool parseArguments(const std::vector<std::string>& args, CompilerOptions& options);

    /**
     * @brief Parsea un archivo de respuesta
     * @param responseFile Ruta al archivo de respuesta
     * @param options Opciones donde almacenar el resultado
     * @return true si el parseo fue exitoso, false en caso de error
     */
    bool parseResponseFile(const std::filesystem::path& responseFile, CompilerOptions& options);

    /**
     * @brief Parsea un argumento individual
     * @param arg Argumento a parsear
     * @param options Opciones donde almacenar
     * @return true si se procesó correctamente
     */
    bool parseArgument(const std::string& arg, CompilerOptions& options);

    /**
     * @brief Parsea un flag (argumento que no toma valor)
     * @param flag Flag a parsear
     * @param options Opciones donde almacenar
     * @return true si se reconoció el flag
     */
    bool parseFlag(const std::string& flag, CompilerOptions& options);

    /**
     * @brief Parsea una opción con valor integrado (= o pegado)
     * @param arg Argumento completo (ej: -std=c++20)
     * @param options Opciones donde almacenar
     * @return true si se procesó correctamente
     */
    bool parseCompoundOption(const std::string& arg, CompilerOptions& options);

    /**
     * @brief Verifica si un string es un archivo de respuesta
     * @param filename Nombre del archivo
     * @return true si es un archivo de respuesta
     */
    bool isResponseFile(const std::string& filename) const;

    /**
     * @brief Separa en argumentos el contenido de un archivo de respuesta
     * @return Los argumentos, o nada si el archivo no se puede leer
     */
    std::optional<std::vector<std::string>> readResponseFile(
        const std::filesystem::path& responseFile) const;

    /**
     * @brief Parsea opciones de warning
     * @param warningSpec Especificación del warning (ej: "no-unused-variable")
     * @param enable Si se debe habilitar o deshabilitar
     * @param options Opciones donde almacenar
     */
    void parseWarningOption(const std::string& warningSpec, bool enable, CompilerOptions& options);

    /**
     * @brief Valida la consistencia de las opciones
     * @param options Opciones a validar
     * @return true si las opciones son consistentes
     */
    bool validateOptions(const CompilerOptions& options) const;

    // Estado interno
    std::vector<std::filesystem::path> openResponseFiles_;  // Para evitar recursión
    int responseFilesRead_ = 0;  // Contando las veces que se repite cada uno
};

}  // namespace cpp20::compiler
