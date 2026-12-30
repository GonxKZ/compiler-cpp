#include <compiler/backend/unwind/UnwindTables.h>

namespace cpp20::compiler::backend::unwind {

bool needsTable(const MachineFunction& function) {
    return function.prologSize != 0 || !function.unwindOperations.empty();
}

}  // namespace cpp20::compiler::backend::unwind
