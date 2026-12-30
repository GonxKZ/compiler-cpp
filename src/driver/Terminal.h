#pragma once

namespace cpp20::compiler::driver {

// Whether the errors go to a terminal that understands colours, and nobody has turned them off
// with the variable NO_COLOR.
bool canShowColor();

}  // namespace cpp20::compiler::driver
