#include <compiler/backend/coff/ObjectWriter.h>
#include <compiler/common/utils/InternalError.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <string>
#include <vector>

using namespace cpp20::compiler::backend;
using testing::HasSubstr;

namespace {

MachineFunction functionNamed(const std::string& name) {
    MachineFunction function;
    function.name = name;
    function.code = {0xC3};
    return function;
}

std::string problemOf(const MachineModule& module) {
    try {
        coff::writeObject(module);
        return "";
    } catch (const cpp20::compiler::utils::InternalError& error) {
        return error.what();
    }
}

}  // namespace

TEST(ObjectWriterTest, TheSameModuleGivesTheSameBytes) {
    MachineModule module;
    module.functions = {functionNamed("f"), functionNamed("a_very_long_name")};
    EXPECT_EQ(coff::writeObject(module), coff::writeObject(module));
    EXPECT_EQ(problemOf({}), "");
}

TEST(ObjectWriterTest, RefusesWhatItCannotWriteYet) {
    MachineModule withData;
    withData.data.resize(1);
    EXPECT_THAT(problemOf(withData), HasSubstr("no sabe escribir datos"));

    MachineModule withRepeated;
    withRepeated.functions = {functionNamed("f")};
    withRepeated.functions[0].mayRepeat = true;
    EXPECT_THAT(problemOf(withRepeated), HasSubstr("«f», que puede repetirse en otros objetos"));

    MachineModule withProlog;
    withProlog.functions = {functionNamed("f")};
    withProlog.functions[0].prologSize = 4;
    EXPECT_THAT(problemOf(withProlog), HasSubstr("«f», que necesita una tabla de desenrollado"));
}

TEST(ObjectWriterTest, RefusesAModuleThatMakesNoSense) {
    MachineModule repeated;
    repeated.functions = {functionNamed("f")};
    repeated.externalSymbols = {"f"};
    EXPECT_THAT(problemOf(repeated), HasSubstr("dos símbolos se llaman «f»"));

    MachineModule unknownSymbol;
    unknownSymbol.functions = {functionNamed("f")};
    unknownSymbol.functions[0].relocations = {{0, RelocationKind::Rel32, "g"}};
    EXPECT_THAT(problemOf(unknownSymbol), HasSubstr("nadie define el símbolo «g»"));

    for (const std::uint32_t alignment : {0U, 3U, 16'384U}) {
        MachineModule misaligned;
        misaligned.functions = {functionNamed("f")};
        misaligned.functions[0].alignment = alignment;
        EXPECT_THAT(problemOf(misaligned), HasSubstr("no se puede alinear"));
    }
}
