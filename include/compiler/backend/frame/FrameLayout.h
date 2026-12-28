#pragma once

#include <compiler/backend/abi/ABIContract.h>

namespace cpp20::compiler::backend {

// La definición es la del contrato de llamada: no hay otra
using FrameLayout = abi::ABIContract::FrameLayout;

}  // namespace cpp20::compiler::backend
