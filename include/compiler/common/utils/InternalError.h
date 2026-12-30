#pragma once

#include <stdexcept>

namespace cpp20::compiler::utils {

// The compiler has made a mistake, whatever the program is. The driver says so and ends with 3.
// Throw it where the alternative is to go on with something invented.
class InternalError : public std::logic_error {
public:
    using std::logic_error::logic_error;
};

}  // namespace cpp20::compiler::utils
