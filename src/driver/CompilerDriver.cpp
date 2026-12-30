#include <compiler/ast/Dump.h>
#include <compiler/driver/CommandLine.h>
#include <compiler/driver/CompilerDriver.h>
#include <compiler/driver/DriverDiagnostics.h>
#include <compiler/driver/ExitCode.h>
#include <compiler/driver/Phases.h>
#include <compiler/driver/Session.h>

#include <cstdio>
#include <exception>
#include <filesystem>
#include <format>
#include <iostream>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#include "Terminal.h"
#include "Version.h"

namespace cpp20::compiler::driver {

namespace {

constexpr const char* HELP = R"(Uso: cpp20-compiler [opciones] archivo

Compilador de C++20 para Windows x64. Esta versión solo traduce funciones sin
parámetros que devuelven un número, como «int main() { return 42; }».

Qué hace con el archivo:
  -c               Lo compila y escribe el objeto, archivo.obj
  -fsyntax-only    Solo dice si está bien
  --emit-ast       Escribe su árbol en la salida estándar
  --emit-ir        Escribe su representación intermedia en la salida estándar

Opciones:
  -o <archivo>     Elige el nombre de lo que escribe
  -I <carpeta>     Busca ahí los archivos que se incluyen
  -D <X>[=<valor>] Define la macro X, que sin valor vale 1
  -U <X>           Deja sin definir la macro X
  -std=c++20       El único estándar que entiende
  @<archivo>       Lee más argumentos de un archivo
  -h, --help       Enseña esta ayuda
  --version        Enseña la versión

Se aceptan, pero no cambian nada: -O0, -O1, -O2, -O3, -Os y -g.

Todavía no se puede preprocesar (-E) ni enlazar, que es lo que se pide cuando no
hay ninguna opción de las primeras. Por eso -I, -D y -U aún no tienen efecto.

Termina con 0 si todo ha ido bien, con 1 si el programa tiene errores, con 2 si la
orden está mal escrita y con 3 si el compilador no ha podido acabar. Si no termina
con 0, no crea el archivo de salida ni cambia el que hubiera.
)";

ExitCode compile(Session& session) {
    const std::string& input = session.options.input;
    const auto [file, problem] = session.sources.load(input);
    if (file == 0) {
        session.diagnostics.error(CANNOT_READ_INPUT, {},
                                  std::format("no se puede leer «{}»: {}", input, problem));
        return ExitCode::InvalidInput;
    }
    std::error_code ignored;  // the output usually does not exist
    if (std::filesystem::equivalent(input, session.options.output, ignored)) {
        session.diagnostics.error(BAD_COMMAND, {},
                                  std::format("«{}» es a la vez la entrada y la salida", input));
        return ExitCode::InvalidCommand;
    }

    if (session.options.action == Action::Preprocess) {
        return preprocess(session, file);
    }
    const auto tokens = openUnit(session, file);
    const auto unit = analyze(*tokens, session);
    if (unit == nullptr) {
        return ExitCode::InvalidInput;
    }
    switch (session.options.action) {
        case Action::CheckSyntax:
            return ExitCode::Success;
        case Action::EmitTree:
            ast::dump(*unit, session.sources, session.output);
            return ExitCode::Success;
        default:
            return generate(*unit, session);
    }
}

ExitCode runSession(Session& session, const std::string& commandError) {
    if (!commandError.empty()) {
        session.diagnostics.error(BAD_COMMAND, {}, commandError);
        return ExitCode::InvalidCommand;
    }
    for (const std::string& option : session.options.withoutEffect) {
        session.diagnostics.warning(OPTION_WITHOUT_EFFECT, {},
                                    std::format("«{}» todavía no cambia nada", option));
    }

    ExitCode result = ExitCode::Success;
    if (session.options.action == Action::ShowHelp) {
        session.output << HELP;
    } else if (session.options.action == Action::ShowVersion) {
        session.output << "cpp20-compiler " << VERSION << '\n';
    } else {
        result = compile(session);
    }
    if (!session.output.flush()) {
        session.diagnostics.error(CANNOT_WRITE_OUTPUT, {},
                                  "no se puede escribir en la salida estándar");
        result = ExitCode::CannotFinish;
    }
    session.diagnostics.finish();
    return result;
}

}  // namespace

int run(int argc, const char* const* argv) noexcept {
    ExitCode result = ExitCode::CannotFinish;
    try {
        CommandLine command =
            readCommandLine(std::vector<std::string>(argv + (argc > 0 ? 1 : 0), argv + argc));
        Session session(std::move(command.options), std::cout, std::cerr, canShowColor());
        try {
            result = runSession(session, command.error);
        } catch (const std::exception& error) {
            session.diagnostics.error(
                INTERNAL_ERROR, {},
                std::format("error del compilador, no de tu programa: {}", error.what()));
        }
    } catch (...) {
        // There was not even memory to say it.
        std::fputs("cpp20-compiler: error: no hay memoria\n", stderr);
    }
    return static_cast<int>(result);
}

}  // namespace cpp20::compiler::driver
