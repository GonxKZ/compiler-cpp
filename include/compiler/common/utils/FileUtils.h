#pragma once

#include <cstdint>
#include <filesystem>
#include <span>
#include <string>
#include <system_error>

namespace cpp20::compiler::utils {

// What the system says about a file, for the user to read.
std::string describe(const std::error_code& error);

// Writes a whole file or changes nothing: a build that stops halfway cannot leave part of an
// object with a recent date. Returns why it could not, or nothing if it is written.
std::string writeFile(const std::filesystem::path& path, std::span<const std::uint8_t> bytes);

}  // namespace cpp20::compiler::utils
