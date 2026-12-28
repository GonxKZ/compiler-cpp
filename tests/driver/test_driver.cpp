#include <compiler/driver/CompilerDriver.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using testing::HasSubstr;
using testing::Not;

namespace {

// Sends a standard stream to a string while the object lives.
class Capture {
public:
    explicit Capture(std::ostream& stream) : stream_(stream), previous_(stream.rdbuf()) {
        stream_.rdbuf(text_.rdbuf());
    }
    ~Capture() { stream_.rdbuf(previous_); }
    Capture(const Capture&) = delete;
    Capture& operator=(const Capture&) = delete;

    std::string text() const { return text_.str(); }

private:
    std::ostream& stream_;
    std::streambuf* previous_;
    std::ostringstream text_;
};

struct Outcome {
    int exitCode;
    std::string out;
    std::string err;
};

Outcome runDriver(std::vector<std::string> args) {
    args.insert(args.begin(), "cpp20-compiler");
    std::vector<char*> argv;
    for (std::string& arg : args) {
        argv.push_back(arg.data());
    }

    const Capture out(std::cout);
    const Capture err(std::cerr);
    cpp20::compiler::CompilerDriver driver;
    const int exitCode = driver.run(static_cast<int>(argv.size()), argv.data());
    return {exitCode, out.text(), err.text()};
}

void write(const std::string& name, const std::string& text) {
    std::ofstream(name, std::ios::binary) << text;
}

std::vector<std::string> filesHere() {
    std::vector<std::string> names;
    for (const auto& entry : std::filesystem::directory_iterator(".")) {
        names.push_back(entry.path().filename().string());
    }
    return names;
}

auto lineCount(const std::string& text) { return std::count(text.begin(), text.end(), '\n'); }

// The compiler used to accept this text, name an output file and end with 0.
class MissingPhaseTest : public testing::Test {
protected:
    void SetUp() override {
        write("basura.cpp", "esto no es C++ en absoluto {{{ ((( ;; @@@ \"sin cerrar\n");
    }

    void TearDown() override {
        EXPECT_THAT(filesHere(), testing::ElementsAre("basura.cpp"));
    }
};

}  // namespace

TEST_F(MissingPhaseTest, Compile) {
    const Outcome result = runDriver({"-c", "basura.cpp"});
    EXPECT_EQ(result.exitCode, 3);
    EXPECT_THAT(result.err, HasSubstr("todavía no sabe compilar (-c)"));
}

TEST_F(MissingPhaseTest, CompileAndLink) {
    const Outcome result = runDriver({"basura.cpp"});
    EXPECT_EQ(result.exitCode, 3);
    EXPECT_THAT(result.err, HasSubstr("todavía no sabe compilar ni enlazar"));
}

TEST_F(MissingPhaseTest, Preprocess) {
    const Outcome result = runDriver({"-E", "basura.cpp"});
    EXPECT_EQ(result.exitCode, 3);
    EXPECT_THAT(result.err, HasSubstr("todavía no sabe preprocesar (-E)"));
}

// Not a missing phase but an option that will not exist.
TEST_F(MissingPhaseTest, Assembly) {
    const Outcome result = runDriver({"-S", "basura.cpp"});
    EXPECT_EQ(result.exitCode, 2);
    EXPECT_THAT(result.err, HasSubstr("no escribe ensamblador (-S)"));
}

TEST_F(MissingPhaseTest, NamesNoFileItHasNotWritten) {
    const Outcome result = runDriver({"-v", "-c", "basura.cpp"});
    EXPECT_EQ(result.exitCode, 3);
    EXPECT_THAT(result.out, HasSubstr("basura.cpp (54 bytes)"));
    EXPECT_THAT(result.out + result.err, Not(HasSubstr("basura.obj")));
}

// Otherwise it would end with 1, because neither of the two files exists.
TEST_F(MissingPhaseTest, DoesNotTakeTheValueOfAnOptionForAnInput) {
    const Outcome result = runDriver({"basura.cpp", "-o", "salida.cpp", "-DNOMBRE=otro.cpp"});
    EXPECT_EQ(result.exitCode, 3) << result.err;
}

TEST(DriverTest, ExplainsAnUnreadableInput) {
    std::filesystem::create_directory("carpeta");

    for (const std::string input : {"no-existe.cpp", "carpeta"}) {
        const Outcome result = runDriver({"-c", input});
        EXPECT_EQ(result.exitCode, 1) << input;
        EXPECT_THAT(result.err, HasSubstr(input));
    }
}

// Each mistake used to print a second error that had nothing to do with it.
TEST(DriverTest, ExplainsEachUsageErrorOnce) {
    write("vacio.rsp", "");
    write("opcion.rsp", "--inventada");
    write("bucle.rsp", "a.cpp @bucle.rsp");
    std::filesystem::create_directory("carpeta");
    // Each one names the next one twice, so nine files are read 511 times.
    write("doble0.rsp", "");
    for (int i = 1; i < 9; ++i) {
        const std::string next = "@doble" + std::to_string(i - 1) + ".rsp";
        write("doble" + std::to_string(i) + ".rsp", next + ' ' + next);
    }

    const std::vector<std::pair<std::vector<std::string>, std::string>> cases{
        {{}, "archivos de entrada"},
        {{"@vacio.rsp"}, "archivos de entrada"},
        {{"--inventada", "a.cpp"}, "'--inventada'"},
        {{"@opcion.rsp", "a.cpp"}, "'--inventada'"},
        {{"@no-existe.rsp", "a.cpp"}, "no-existe.rsp"},
        {{"@carpeta", "a.cpp"}, "carpeta"},
        {{"@bucle.rsp"}, "bucle.rsp"},
        {{"@doble8.rsp", "a.cpp"}, "más de 200 archivos de respuesta"},
        {{"a.cpp", "-o"}, "'-o'"},
        {{"-c", "-E", "a.cpp"}, "una fase"},
        {{"-std=c++98", "a.cpp"}, "'c++98'"},
    };
    for (const auto& [args, expected] : cases) {
        const Outcome result = runDriver(args);
        EXPECT_EQ(result.exitCode, 2) << expected;
        EXPECT_THAT(result.err, HasSubstr(expected));
        EXPECT_EQ(lineCount(result.err), 1) << result.err;
    }
}

TEST(DriverTest, ReadsEveryArgumentOfAResponseFile) {
    write("a.cpp", "");
    write("b.cpp", "");
    write("orden.rsp", "a.cpp\n-v");

    const Outcome result = runDriver({"@orden.rsp", "@orden.rsp", "b.cpp"});
    EXPECT_EQ(result.exitCode, 3);
    EXPECT_THAT(result.out, HasSubstr("a.cpp"));
    EXPECT_THAT(result.out, HasSubstr("b.cpp"));
}

// 200 is the limit, also when each file is inside another: it has to fit in the stack.
TEST(DriverTest, ReadsAsManyResponseFilesAsTheLimitAllows) {
    write("a.cpp", "");
    write("1.rsp", "");
    for (int i = 2; i <= 201; ++i) {
        write(std::to_string(i) + ".rsp", "@" + std::to_string(i - 1) + ".rsp");
    }

    EXPECT_EQ(runDriver({"@200.rsp", "a.cpp"}).exitCode, 3);
    EXPECT_EQ(runDriver({"@201.rsp", "a.cpp"}).exitCode, 2);
}

TEST(DriverTest, VersionIsTheOneOfTheProject) {
    const Outcome result = runDriver({"--version"});
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_EQ(result.out, "cpp20-compiler " PROJECT_VERSION "\n");
}

TEST(DriverTest, HelpAdmitsThatItCannotCompile) {
    const Outcome result = runDriver({"--help"});
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_THAT(result.out, HasSubstr("--version"));
    EXPECT_THAT(result.out, HasSubstr("no compila"));
    // The parser takes these options, but nothing reads them.
    for (const char* option : {"-O", "-g", "-D", "-I", "-L", "-l", "-W", "-S", "-pedantic"}) {
        EXPECT_THAT(result.out, Not(HasSubstr(std::string("  ") + option))) << option;
    }
}
