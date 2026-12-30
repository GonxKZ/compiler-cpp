#include <compiler/backend/unwind/UnwindTables.h>
#include <gtest/gtest.h>

using namespace cpp20::compiler::backend;

TEST(UnwindTablesTest, OnlyAFunctionWithAPrologNeedsATable) {
    MachineFunction function;
    function.name = "f";
    function.code = {0xC3};
    EXPECT_FALSE(unwind::needsTable(function));

    MachineFunction withProlog = function;
    withProlog.prologSize = 4;
    EXPECT_TRUE(unwind::needsTable(withProlog));

    MachineFunction withOperations = function;
    withOperations.unwindOperations.push_back(
        {.kind = UnwindKind::AllocateStack, .offsetAfter = 4, .value = 40});
    EXPECT_TRUE(unwind::needsTable(withOperations));
}
