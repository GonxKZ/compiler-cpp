#pragma once

#include <cstdint>

namespace cpp20::compiler::diagnostics {

// The number that SourceManager gives to a text. 0 is none.
using FileId = std::uint32_t;

// A byte of a source text. SourceManager works out the line and the column, and only
// when somebody is going to read them.
struct SourceLocation {
    FileId file = 0;
    std::uint32_t offset = 0;

    friend bool operator==(const SourceLocation&, const SourceLocation&) = default;
};

// From its first byte to the one after the last.
struct SourceRange {
    SourceLocation begin;
    SourceLocation end;
};

}  // namespace cpp20::compiler::diagnostics
