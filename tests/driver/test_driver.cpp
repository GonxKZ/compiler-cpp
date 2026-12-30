#include <compiler/driver/CompilerDriver.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <streambuf>
#include <string>
#include <vector>

#include "run_driver.h"

using namespace cpp20::compiler::driver;
using testing::ElementsAre;
using testing::HasSubstr;
using testing::Not;

namespace {

constexpr const char* RET42 = "int main() { return 42; }\n";

}  // namespace

TEST(DriverTest, CompilesTheFirstProgram) {
    write("ret42.cpp", RET42);
    const Outcome result = runDriver({"-c", "ret42.cpp", "-o", "salida.obj"});
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_EQ(result.out + result.err, "");
    EXPECT_THAT(filesHere(), ElementsAre("ret42.cpp", "salida.obj"));

    const std::string object = read("salida.obj");
    EXPECT_THAT(object, HasSubstr(std::string("\xB8\x2A\0\0\0\xC3", 6)));
    EXPECT_THAT(object, HasSubstr("main"));
}

TEST(DriverTest, WritesTheObjectInTheCurrentFolder) {
    std::filesystem::create_directory("fuentes");
    write("fuentes/ret42.cpp", RET42);
    EXPECT_EQ(runDriver({"-c", "fuentes/ret42.cpp"}).exitCode, 0);
    EXPECT_THAT(filesHere(), ElementsAre("fuentes", "ret42.obj"));
}

// The object says nothing of the date, the machine or the name of the file.
TEST(DriverTest, TheSameProgramGivesTheSameBytes) {
    write("a.cpp", RET42);
    write("b.cpp", RET42);
    ASSERT_EQ(runDriver({"-c", "a.cpp", "-o", "a.obj"}).exitCode, 0);
    ASSERT_EQ(runDriver({"-c", "a.cpp", "-o", "otra.obj"}).exitCode, 0);
    ASSERT_EQ(runDriver({"-c", "b.cpp", "-o", "b.obj"}).exitCode, 0);
    EXPECT_EQ(read("a.obj"), read("otra.obj"));
    EXPECT_EQ(read("a.obj"), read("b.obj"));
}

TEST(DriverTest, ShowsWhatEachPhaseGives) {
    write("ret42.cpp", RET42);
    const Outcome tree = runDriver({"--emit-ast", "ret42.cpp"});
    EXPECT_EQ(tree.exitCode, 0);
    EXPECT_EQ(tree.err, "");
    EXPECT_EQ(tree.out,
              "TranslationUnit\n"
              "  Function main «int ()» <ret42.cpp:1:1-1:26>\n"
              "    Compound <ret42.cpp:1:12-1:26>\n"
              "      Return <ret42.cpp:1:14-1:24>\n"
              "        Literal 42 «int» <ret42.cpp:1:21-1:23>\n");

    const Outcome ir = runDriver({"--emit-ir", "ret42.cpp"});
    EXPECT_EQ(ir.exitCode, 0);
    EXPECT_EQ(ir.err, "");
    EXPECT_EQ(ir.out,
              "function main -> i32\n"
              "  block 0:\n"
              "    return 42:i32\n");

    const Outcome check = runDriver({"-fsyntax-only", "ret42.cpp"});
    EXPECT_EQ(check.exitCode, 0);
    EXPECT_EQ(check.out + check.err, "");
    EXPECT_THAT(filesHere(), ElementsAre("ret42.cpp"));
}

TEST(DriverTest, SaysWhichPhaseIsMissing) {
    write("ret42.cpp", RET42);
    const Outcome preprocess = runDriver({"-E", "ret42.cpp"});
    EXPECT_EQ(preprocess.exitCode, 3);
    EXPECT_EQ(preprocess.out, "");
    EXPECT_EQ(
        preprocess.err,
        "cpp20-compiler: error: este compilador todavía no sabe preprocesar («-E») [E9003]\n");

    const Outcome link = runDriver({"ret42.cpp", "-o", "ret42.exe"});
    EXPECT_EQ(link.exitCode, 3);
    EXPECT_EQ(link.err,
              "cpp20-compiler: error: este compilador todavía no sabe enlazar: con «-c» escribe el "
              "objeto [E9003]\n");
    EXPECT_THAT(filesHere(), ElementsAre("ret42.cpp"));

    // The errors of the program come first: they do not need the phase that is missing.
    write("mal.cpp", "int main() { return 42 }\n");
    EXPECT_EQ(runDriver({"mal.cpp"}).exitCode, 1);
}

TEST(DriverTest, AnErrorDoesNotTouchTheOutput) {
    write("bien.cpp", RET42);
    write("mal.cpp", "int main() { return y; }\n");
    write("viejo.obj", "lo que hubiera");

    EXPECT_EQ(runDriver({"-c", "mal.cpp", "-o", "nuevo.obj"}).exitCode, 1);
    EXPECT_EQ(runDriver({"-c", "mal.cpp", "-o", "viejo.obj"}).exitCode, 1);
    EXPECT_EQ(runDriver({"-c", "no-existe.cpp", "-o", "viejo.obj"}).exitCode, 1);
    EXPECT_EQ(runDriver({"-c", "bien.cpp", "-o", "viejo.obj", "-x"}).exitCode, 2);
    EXPECT_EQ(runDriver({"-E", "bien.cpp", "-o", "viejo.obj"}).exitCode, 3);
    EXPECT_EQ(runDriver({"bien.cpp", "-o", "viejo.obj"}).exitCode, 3);
    EXPECT_EQ(read("viejo.obj"), "lo que hubiera");
    EXPECT_THAT(filesHere(), ElementsAre("bien.cpp", "mal.cpp", "viejo.obj"));

    EXPECT_EQ(runDriver({"-c", "bien.cpp", "-o", "viejo.obj"}).exitCode, 0);
    EXPECT_NE(read("viejo.obj"), "lo que hubiera");
}

TEST(DriverTest, SaysWhyItCannotWriteTheObject) {
    write("ret42.cpp", RET42);
    std::filesystem::create_directory("carpeta");

    const Outcome folder = runDriver({"-c", "ret42.cpp", "-o", "carpeta"});
    EXPECT_EQ(folder.exitCode, 3);
    EXPECT_EQ(folder.err,
              "cpp20-compiler: error: no se puede escribir «carpeta»: es una carpeta [E9004]\n");
    const Outcome missing = runDriver({"-c", "ret42.cpp", "-o", "falta/a.obj"});
    EXPECT_EQ(missing.exitCode, 3);
    EXPECT_THAT(missing.err, HasSubstr("no existe la carpeta"));
    EXPECT_THAT(filesHere(), ElementsAre("carpeta", "ret42.cpp"));
}

TEST(DriverTest, SaysThatItCannotWriteInTheStandardOutput) {
    // It takes nothing, like the one of a full disk.
    struct : std::streambuf {
    } full;
    const Capture err(std::cerr);
    std::streambuf* const previous = std::cout.rdbuf(&full);
    const std::vector<const char*> arguments{"cpp20-compiler", "--version"};
    const int exitCode = run(static_cast<int>(arguments.size()), arguments.data());
    std::cout.rdbuf(previous);
    EXPECT_EQ(exitCode, 3);
    EXPECT_EQ(err.text(),
              "cpp20-compiler: error: no se puede escribir en la salida estándar [E9004]\n");
}

TEST(DriverTest, TheOutputCannotBeTheInput) {
    write("ret42.cpp", RET42);
    write("sin.obj", RET42);
    for (const std::vector<std::string>& arguments : {
             std::vector<std::string>{"-c", "ret42.cpp", "-o", "./ret42.cpp"},
             std::vector<std::string>{"-c", "sin.obj"},
         }) {
        const Outcome result = runDriver(arguments);
        EXPECT_EQ(result.exitCode, 2);
        EXPECT_THAT(result.err, HasSubstr("es a la vez la entrada y la salida [E9002]\n"));
        EXPECT_EQ(read(arguments[1]), RET42);
    }
}

TEST(DriverTest, ExplainsAnUnreadableInput) {
    std::filesystem::create_directory("carpeta");
    EXPECT_EQ(runDriver({"-c", "no-existe.cpp"}).err,
              "cpp20-compiler: error: no se puede leer «no-existe.cpp»: no existe [E9001]\n");
    const Outcome folder = runDriver({"-c", "carpeta"});
    EXPECT_EQ(folder.exitCode, 1);
    EXPECT_THAT(folder.err, HasSubstr("no se puede leer «carpeta»"));
}

// Neither of them ends on its own, or fits in memory.
TEST(DriverTest, RefusesAnInputThatIsTooBig) {
    const std::string expected = "pasa del límite de 256 MB [E9001]\n";
    std::ofstream("grande.cpp").close();
    std::filesystem::resize_file("grande.cpp", (std::uintmax_t{256} << 20) + 1);
    const Outcome big = runDriver({"-fsyntax-only", "grande.cpp"});
    EXPECT_EQ(big.exitCode, 1);
    EXPECT_THAT(big.err, HasSubstr(expected));

#ifndef _WIN32
    const Outcome endless = runDriver({"-fsyntax-only", "/dev/zero"});
    EXPECT_EQ(endless.exitCode, 1);
    EXPECT_THAT(endless.err, HasSubstr(expected));
#endif
}

// Each mistake used to print a second error that had nothing to do with it.
TEST(DriverTest, ExplainsAUsageErrorOnce) {
    for (const std::vector<std::string>& arguments : {
             std::vector<std::string>{},
             std::vector<std::string>{"--inventada", "a.cpp"},
             std::vector<std::string>{"--help", "--inventada"},
             std::vector<std::string>{"a.cpp", "b.cpp"},
         }) {
        const Outcome result = runDriver(arguments);
        EXPECT_EQ(result.exitCode, 2);
        EXPECT_EQ(result.out, "");
        EXPECT_THAT(result.err, testing::StartsWith("cpp20-compiler: error: "));
        EXPECT_THAT(result.err, testing::EndsWith(" [E9002]\n"));
        EXPECT_EQ(std::ranges::count(result.err, '\n'), 1) << result.err;
    }
}

TEST(DriverTest, WarnsAboutTheOptionsThatChangeNothing) {
    write("ret42.cpp", RET42);
    ASSERT_EQ(runDriver({"-c", "ret42.cpp", "-o", "a.obj"}).exitCode, 0);
    const Outcome result = runDriver({"-c", "-O2", "-g", "ret42.cpp", "-o", "b.obj"});
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_EQ(result.err,
              "cpp20-compiler: aviso: «-O2» todavía no cambia nada [A9005]\n"
              "cpp20-compiler: aviso: «-g» todavía no cambia nada [A9005]\n");
    EXPECT_EQ(read("a.obj"), read("b.obj"));
}

TEST(DriverTest, VersionIsTheOneOfTheProject) {
    const Outcome result = runDriver({"--version"});
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_EQ(result.out, "cpp20-compiler " PROJECT_VERSION "\n");
}

// An option that is not in the help, or one that is and does not exist.
TEST(DriverTest, HelpHasTheOptionsThatExist) {
    write("ret42.cpp", RET42);
    const Outcome help = runDriver({"--help"});
    EXPECT_EQ(help.exitCode, 0);
    EXPECT_EQ(help.err, "");
    for (const std::string option :
         {"-c", "-fsyntax-only", "--emit-ast", "--emit-ir", "-E", "-std=c++20", "-O0", "-O1", "-O2",
          "-O3", "-Os", "-g", "-h", "--help", "--version"}) {
        EXPECT_THAT(help.out, HasSubstr(option));
        EXPECT_NE(runDriver({option, "ret42.cpp"}).exitCode, 2) << option;
    }
    for (const std::string option : {"-o", "-I", "-D", "-U"}) {
        EXPECT_THAT(help.out, HasSubstr("\n  " + option + " <"));
        EXPECT_NE(runDriver({"-c", option, "x", "ret42.cpp"}).exitCode, 2) << option;
    }
    for (const std::string option : {"-S", "-L", "-W", "-v", "-pedantic"}) {
        EXPECT_THAT(help.out, Not(HasSubstr("  " + option)));
        EXPECT_EQ(runDriver({option, "ret42.cpp"}).exitCode, 2) << option;
    }
}
