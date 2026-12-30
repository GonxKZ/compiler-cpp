#include <compiler/driver/CommandLine.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <filesystem>
#include <format>
#include <fstream>
#include <optional>
#include <sstream>
#include <string_view>
#include <utility>

namespace cpp20::compiler::driver {

namespace {

// If each file names the next one twice, 31 of them are enough to read the last one 2^30 times.
// With this limit, a chain of files that name one another also fits in the stack.
constexpr int MAX_RESPONSE_FILES = 200;

struct ActionOption {
    std::string_view name;
    Action action;
};

constexpr std::array ACTIONS = {
    ActionOption{"-c", Action::Compile},
    ActionOption{"-fsyntax-only", Action::CheckSyntax},
    ActionOption{"-E", Action::Preprocess},
    ActionOption{"--emit-ast", Action::EmitTree},
    ActionOption{"--emit-ir", Action::EmitIR},
    ActionOption{"--help", Action::ShowHelp},
    ActionOption{"-h", Action::ShowHelp},
    ActionOption{"/?", Action::ShowHelp},
    ActionOption{"--version", Action::ShowVersion},
};

constexpr std::array<std::string_view, 6> WITHOUT_EFFECT = {"-O0", "-O1", "-O2",
                                                            "-O3", "-Os", "-g"};

// The options that take a value, in the same argument or in the next one.
constexpr std::array<std::string_view, 4> WITH_VALUE = {"-o", "-I", "-D", "-U"};

class Reader {
public:
    CommandLine read(const std::vector<std::string>& arguments) {
        if (readAll(arguments)) {
            check();
        }
        return std::move(result_);
    }

private:
    // They return false after leaving the error in the result.
    bool readAll(const std::vector<std::string>& arguments) {
        for (std::size_t i = 0; i < arguments.size(); ++i) {
            const std::string& argument = arguments[i];
            if (const auto option = std::ranges::find(WITH_VALUE, argument.substr(0, 2));
                option != WITH_VALUE.end()) {
                std::string value = argument.substr(2);
                if (value.empty()) {
                    if (++i == arguments.size()) {
                        return fail(std::format("falta algo detrás de «{}»", argument));
                    }
                    value = arguments[i];
                }
                if (!readValue(*option, value)) {
                    return false;
                }
            } else if (argument.starts_with('@') ? !readResponseFile(argument.substr(1))
                                                 : !readArgument(argument)) {
                return false;
            }
        }
        return true;
    }

    bool readValue(std::string_view option, const std::string& value) {
        CompilerOptions& options = result_.options;
        if (option == "-o") {
            if (value.empty() || !options.output.empty()) {
                return fail("«-o» necesita un solo nombre de archivo");
            }
            options.output = value;
        } else if (option == "-I") {
            options.preprocessor.includeFolders.emplace_back(value);
        } else {
            std::optional<frontend::MacroOption> macro =
                option == "-D" ? frontend::readDefinition(value) : frontend::readRemoval(value);
            if (!macro) {
                return fail(std::format("«{} {}» no nombra bien una macro", option, value));
            }
            options.preprocessor.macros.push_back(std::move(*macro));
        }
        return true;
    }

    bool readArgument(const std::string& argument) {
        CompilerOptions& options = result_.options;
        if (const auto found = std::ranges::find(ACTIONS, argument, &ActionOption::name);
            found != ACTIONS.end()) {
            if (!action_.empty() && options.action != found->action) {
                return fail(
                    std::format("«{}» y «{}» no se pueden pedir a la vez", action_, argument));
            }
            action_ = argument;
            options.action = found->action;
        } else if (std::ranges::find(WITHOUT_EFFECT, argument) != WITHOUT_EFFECT.end()) {
            options.withoutEffect.push_back(argument);
        } else if (argument == "-S") {
            return fail("este compilador no escribe ensamblador («-S»)");
        } else if (argument.starts_with("-std=") && argument != "-std=c++20") {
            return fail(std::format("este compilador solo lee C++20, no «{}»", argument.substr(5)));
        } else if (argument.starts_with('-') && argument != "-std=c++20") {
            return fail(std::format("no existe la opción «{}»", argument));
        } else if (!argument.starts_with('-')) {
            if (hasInput_) {
                return fail(std::format("hay más de un archivo de entrada: «{}» y «{}»",
                                        options.input, argument));
            }
            hasInput_ = true;
            options.input = argument;
        }
        return true;
    }

    // One argument is what there is between two spaces. A `#` starts a comment.
    bool readResponseFile(const std::string& name) {
        if (std::ranges::find(openFiles_, name) != openFiles_.end()) {
            return fail(std::format("el archivo de respuesta «{}» se incluye a sí mismo", name));
        }
        if (++filesRead_ > MAX_RESPONSE_FILES) {
            return fail(
                std::format("la orden lee más de {} archivos de respuesta", MAX_RESPONSE_FILES));
        }

        std::ifstream file{std::filesystem::path(name)};
        std::vector<std::string> arguments;
        for (std::string line; std::getline(file, line);) {
            std::istringstream words(line.substr(0, line.find('#')));
            for (std::string word; words >> word;) {
                arguments.push_back(word);
            }
        }
        // On Linux a folder opens without an error, and reading it is what fails.
        if (!file.is_open() || file.bad()) {
            return fail(std::format("no se puede leer el archivo de respuesta «{}»", name));
        }

        openFiles_.push_back(name);
        const bool isRight = readAll(arguments);
        openFiles_.pop_back();
        return isRight;
    }

    // What can only be seen with the whole command.
    void check() {
        CompilerOptions& options = result_.options;
        const Action action = options.action;
        if (action == Action::ShowHelp || action == Action::ShowVersion) {
            return;
        }
        if (!hasInput_) {
            fail("falta el archivo de entrada");
        } else if (!options.output.empty() && action != Action::Link && action != Action::Compile &&
                   action != Action::Preprocess) {
            fail(std::format("«{}» no escribe ningún archivo: sobra «-o»", action_));
        } else if (options.output.empty() && action == Action::Compile) {
            // In the current folder
            options.output =
                std::filesystem::path(options.input).filename().replace_extension(".obj");
        }
    }

    bool fail(std::string error) {
        result_.error = std::move(error);
        return false;
    }

    CommandLine result_;
    std::string action_;  // the option that asks for it, as it is written
    bool hasInput_ = false;
    std::vector<std::string> openFiles_;  // the ones that are being read, one inside another
    int filesRead_ = 0;                   // each one as many times as it is read
};

}  // namespace

CommandLine readCommandLine(const std::vector<std::string>& arguments) {
    return Reader().read(arguments);
}

}  // namespace cpp20::compiler::driver
