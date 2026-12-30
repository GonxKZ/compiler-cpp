// What other tools read in the objects. Only on Linux.

#include <compiler/backend/coff/COFFWriter.h>
#include <compiler/backend/coff/ObjectWriter.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <cstdio>
#include <fstream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

using namespace cpp20::compiler::backend;
using testing::HasSubstr;
using testing::Not;

namespace {

void write(const std::string& name, const std::vector<std::uint8_t>& bytes) {
    std::ofstream file(name, std::ios::binary);
    for (const std::uint8_t byte : bytes) {
        file.put(static_cast<char>(byte));
    }
}

// What a command writes, errors included, and at the end how it has ended.
std::string run(const std::string& command) {
    std::string output;
    FILE* pipe = popen((command + " 2>&1; echo \"exit: $?\"").c_str(), "r");
    if (pipe == nullptr) {
        return "the shell does not start";
    }
    for (int character = std::fgetc(pipe); character != EOF; character = std::fgetc(pipe)) {
        output += static_cast<char>(character);
    }
    pclose(pipe);
    return output;
}

class LLVMTest : public testing::Test {
protected:
    void SetUp() override {
        for (const std::string_view tool : {LLVM_READOBJ, LLVM_DLLTOOL, LLD_LINK}) {
            if (tool.empty()) {
                GTEST_SKIP() << "one of the tools of LLVM is missing";
            }
        }
    }
};

}  // namespace

TEST_F(LLVMTest, ReadsEveryFunctionWithoutWarnings) {
    MachineFunction caller;
    caller.name = "caller";
    caller.code = {0xE8, 0, 0, 0, 0, 0xC3};  // call …; ret
    caller.relocations = {{1, RelocationKind::Rel32, "a_name_of_24_characters_"}};
    MachineFunction hidden;
    hidden.name = "a_name_of_24_characters_";
    hidden.code = {0xE8, 0, 0, 0, 0, 0xC3};
    hidden.relocations = {{1, RelocationKind::Rel32, "caller"}};
    hidden.alignment = 32;
    hidden.isExternal = false;
    write("two.obj", coff::writeObject({.functions = {caller, hidden},
                                        .data = {},
                                        .externalSymbols = {"__imp_ExitProcess"}}));

    const std::string dump = run(LLVM_READOBJ " --all two.obj");
    EXPECT_THAT(dump, HasSubstr("exit: 0"));
    EXPECT_THAT(dump, Not(HasSubstr("warning")));
    EXPECT_THAT(dump, HasSubstr("Characteristics [ (0x0)"));
    EXPECT_THAT(dump, HasSubstr("IMAGE_SCN_ALIGN_32BYTES"));
    EXPECT_THAT(dump, HasSubstr("0x1 IMAGE_REL_AMD64_REL32 a_name_of_24_characters_ (1)"));
    EXPECT_THAT(dump, HasSubstr("0x21 IMAGE_REL_AMD64_REL32 caller (0)"));

    const auto symbol = [&dump](const std::string& name) {
        const std::size_t start = dump.find("Name: " + name + "\n");
        return start == std::string::npos ? "" : dump.substr(start, dump.find('}', start) - start);
    };
    EXPECT_THAT(symbol("caller"),
                testing::AllOf(HasSubstr("Value: 0\n"), HasSubstr("Section: .text (1)"),
                               HasSubstr("ComplexType: Function (0x2)"),
                               HasSubstr("StorageClass: External (0x2)")));
    EXPECT_THAT(symbol("a_name_of_24_characters_"),
                testing::AllOf(HasSubstr("Value: 32\n"), HasSubstr("Section: .text (1)"),
                               HasSubstr("StorageClass: Static (0x3)")));
    EXPECT_THAT(symbol("__imp_ExitProcess"),
                testing::AllOf(HasSubstr("Value: 0\n"), HasSubstr("IMAGE_SYM_UNDEFINED (0)"),
                               HasSubstr("StorageClass: External (0x2)")));
}

// The linker finds the function of Windows by its name, which has more than 8 characters, and
// writes its address where the relocation says.
TEST_F(LLVMTest, LinksACallToWindows) {
    coff::COFFObject object;
    object.sections.resize(1);
    object.sections[0].name = ".text";
    object.sections[0].characteristics = 0x60500020;
    object.sections[0].data = {
        0x48, 0x83, 0xEC, 0x28,        // sub rsp, 40
        0xB9, 7,    0,    0,    0,     // mov ecx, 7
        0xFF, 0x15, 0,    0,    0, 0,  // call [rip + __imp_ExitProcess]
        0xCC,                          // int3
    };
    object.sections[0].relocations = {{11, 1, coff::IMAGE_REL_AMD64_REL32}};
    object.symbols.push_back({.name = "main", .sectionNumber = 1, .type = 0x20});
    object.symbols.push_back({.name = "__imp_ExitProcess"});
    write("seven.obj", coff::writeCOFF(object));
    std::ofstream("kernel32.def") << "LIBRARY KERNEL32.dll\nEXPORTS\n  ExitProcess\n";

    EXPECT_EQ(run(LLVM_DLLTOOL " -m i386:x86-64 -d kernel32.def -l kernel32.lib"), "exit: 0\n");
    EXPECT_EQ(run(LLD_LINK " /entry:main /subsystem:console /nodefaultlib /out:seven.exe "
                           "seven.obj kernel32.lib"),
              "exit: 0\n");
    EXPECT_THAT(run(LLVM_READOBJ " --coff-imports seven.exe"),
                testing::AllOf(HasSubstr("Name: KERNEL32.dll"), HasSubstr("Symbol: ExitProcess")));
}
