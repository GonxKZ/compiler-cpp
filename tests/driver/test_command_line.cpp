#include <compiler/driver/CommandLine.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <format>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "run_driver.h"

using namespace cpp20::compiler::driver;
using cpp20::compiler::frontend::MacroOption;
using testing::ElementsAre;
using testing::HasSubstr;

namespace {

CompilerOptions optionsOf(const std::vector<std::string>& arguments) {
    const CommandLine command = readCommandLine(arguments);
    EXPECT_EQ(command.error, "");
    return command.options;
}

}  // namespace

TEST(CommandLineTest, ReadsWhatTheCommandAsksFor) {
    const std::vector<std::pair<std::string, Action>> cases{
        {"-c", Action::Compile},
        {"-fsyntax-only", Action::CheckSyntax},
        {"-E", Action::Preprocess},
        {"--emit-ast", Action::EmitTree},
        {"--emit-ir", Action::EmitIR},
        {"--help", Action::ShowHelp},
        {"-h", Action::ShowHelp},
        {"/?", Action::ShowHelp},
        {"--version", Action::ShowVersion},
    };
    for (const auto& [option, action] : cases) {
        EXPECT_EQ(optionsOf({option, "a.cpp"}).action, action) << option;
        EXPECT_EQ(optionsOf({"a.cpp", option, option}).action, action) << option;
    }
    EXPECT_EQ(optionsOf({"a.cpp"}).action, Action::Link);
    EXPECT_EQ(optionsOf({"--help"}).action, Action::ShowHelp);
}

// `-o file` used to take the file for another input.
TEST(CommandLineTest, ReadsTheOutputInBothForms) {
    for (const std::vector<std::string>& arguments : {
             std::vector<std::string>{"-c", "a.cpp", "-o", "b.obj"},
             std::vector<std::string>{"-o", "b.obj", "a.cpp", "-c"},
             std::vector<std::string>{"-ob.obj", "-c", "a.cpp"},
         }) {
        const CompilerOptions options = optionsOf(arguments);
        EXPECT_EQ(options.input, "a.cpp");
        EXPECT_EQ(options.output, "b.obj");
    }
}

TEST(CommandLineTest, AnObjectWithoutANameTakesTheOneOfTheInput) {
    const std::vector<std::pair<std::string, std::string>> cases{
        {"a.cpp", "a.obj"},   {"src/a.b.cpp", "a.b.obj"}, {"../a", "a.obj"},
        {"a.obj/b", "b.obj"}, {".cpp", ".cpp.obj"},
    };
    for (const auto& [input, output] : cases) {
        EXPECT_EQ(optionsOf({"-c", input}).output, output) << input;
    }
    EXPECT_EQ(optionsOf({"a.cpp"}).output, "");
}

// The preprocessor needs them as they come: the last one about a name wins.
TEST(CommandLineTest, KeepsTheOrderOfTheMacros) {
    EXPECT_THAT(optionsOf({"-DA=1", "-UA", "a.cpp"}).preprocessor.macros,
                ElementsAre(MacroOption{"A", "1"}, MacroOption{"A", std::nullopt}));
    EXPECT_THAT(optionsOf({"-UA", "-DA=1", "a.cpp"}).preprocessor.macros,
                ElementsAre(MacroOption{"A", std::nullopt}, MacroOption{"A", "1"}));
    EXPECT_THAT(optionsOf({"-D", "A", "a.cpp", "-U", "B", "-DC=x=y"}).preprocessor.macros,
                ElementsAre(MacroOption{"A", "1"}, MacroOption{"B", std::nullopt},
                            MacroOption{"C", "x=y"}));
}

TEST(CommandLineTest, TheValueOfAnOptionIsNotAnInput) {
    const CompilerOptions options =
        optionsOf({"-Ifuentes.cpp", "-I", "otra", "-DARCHIVO=datos.cpp", "a.cpp"});
    EXPECT_EQ(options.input, "a.cpp");
    EXPECT_THAT(options.preprocessor.includeFolders, ElementsAre("fuentes.cpp", "otra"));
    EXPECT_THAT(options.preprocessor.macros, ElementsAre(MacroOption{"ARCHIVO", "datos.cpp"}));
}

TEST(CommandLineTest, RemembersTheOptionsThatChangeNothing) {
    EXPECT_THAT(optionsOf({"-O2", "-g", "-std=c++20", "a.cpp", "-Os"}).withoutEffect,
                ElementsAre("-O2", "-g", "-Os"));
}

TEST(CommandLineTest, SaysWhatIsWrong) {
    write("vacio.rsp", "");
    write("opcion.rsp", "--inventada");
    write("bucle.rsp", "a.cpp @bucle.rsp");
    std::filesystem::create_directory("carpeta");
    // Each one names the next one twice, so nine files are read 511 times.
    write("doble0.rsp", "");
    for (int i = 1; i < 9; ++i) {
        write(std::format("doble{}.rsp", i), std::format("@doble{0}.rsp @doble{0}.rsp", i - 1));
    }

    const std::vector<std::pair<std::vector<std::string>, std::string>> cases{
        {{}, "falta el archivo de entrada"},
        {{"-c"}, "falta el archivo de entrada"},
        {{"@vacio.rsp"}, "falta el archivo de entrada"},
        {{"a.cpp", "b.cpp"}, "hay más de un archivo de entrada: «a.cpp» y «b.cpp»"},
        {{"--inventada", "a.cpp"}, "no existe la opción «--inventada»"},
        {{"--help", "--inventada"}, "no existe la opción «--inventada»"},
        {{"@opcion.rsp", "a.cpp"}, "no existe la opción «--inventada»"},
        {{"-Wall", "a.cpp"}, "no existe la opción «-Wall»"},
        {{"-lm", "a.cpp"}, "no existe la opción «-lm»"},
        {{"-", "a.cpp"}, "no existe la opción «-»"},
        {{"-c", "-E", "a.cpp"}, "«-c» y «-E» no se pueden pedir a la vez"},
        {{"-S", "a.cpp"}, "este compilador no escribe ensamblador («-S»)"},
        {{"-std=c++17", "a.cpp"}, "este compilador solo lee C++20, no «c++17»"},
        {{"a.cpp", "-o"}, "falta algo detrás de «-o»"},
        {{"a.cpp", "-D"}, "falta algo detrás de «-D»"},
        {{"a.cpp", "-o", ""}, "«-o» necesita un solo nombre de archivo"},
        {{"-c", "a.cpp", "-o", "a", "-ob"}, "«-o» necesita un solo nombre de archivo"},
        {{"-fsyntax-only", "a.cpp", "-ob"},
         "«-fsyntax-only» no escribe ningún archivo: sobra «-o»"},
        {{"-D=1", "a.cpp"}, "«-D =1» no nombra bien una macro"},
        {{"-UA=1", "a.cpp"}, "«-U A=1» no nombra bien una macro"},
        {{"@no-existe.rsp", "a.cpp"}, "no se puede leer el archivo de respuesta «no-existe.rsp»"},
        {{"@carpeta", "a.cpp"}, "no se puede leer el archivo de respuesta «carpeta»"},
        {{"@bucle.rsp"}, "el archivo de respuesta «bucle.rsp» se incluye a sí mismo"},
        {{"@doble8.rsp", "a.cpp"}, "la orden lee más de 200 archivos de respuesta"},
    };
    for (const auto& [arguments, error] : cases) {
        EXPECT_EQ(readCommandLine(arguments).error, error);
    }
}

TEST(CommandLineTest, ReadsEveryArgumentOfAResponseFile) {
    write("orden.rsp", "-DA -DB # -DC\n\n  a.cpp\t-c\r\n@otra.rsp");
    write("otra.rsp", "-DD -o");
    EXPECT_EQ(readCommandLine({"@orden.rsp"}).error, "falta algo detrás de «-o»");

    write("otra.rsp", "-DD -o b.obj");
    const CompilerOptions options = optionsOf({"@orden.rsp", "-DE"});
    EXPECT_THAT(options.preprocessor.macros,
                ElementsAre(MacroOption{"A", "1"}, MacroOption{"B", "1"}, MacroOption{"D", "1"},
                            MacroOption{"E", "1"}));
    EXPECT_EQ(options.input, "a.cpp");
    EXPECT_EQ(options.output, "b.obj");
    EXPECT_EQ(options.action, Action::Compile);
}

// 200 is the limit, also when each file is inside another: it has to fit in the stack.
TEST(CommandLineTest, ReadsAsManyResponseFilesAsTheLimitAllows) {
    write("1.rsp", "a.cpp");
    for (int i = 2; i <= 201; ++i) {
        write(std::to_string(i) + ".rsp", "@" + std::to_string(i - 1) + ".rsp");
    }
    EXPECT_EQ(optionsOf({"@200.rsp"}).input, "a.cpp");
    EXPECT_THAT(readCommandLine({"@201.rsp"}).error, HasSubstr("más de 200"));
}
