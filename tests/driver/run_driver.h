#pragma once

#include <compiler/driver/CompilerDriver.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

namespace cpp20::compiler::driver {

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

inline Outcome runDriver(const std::vector<std::string>& arguments) {
    std::vector<const char*> argv{"cpp20-compiler"};
    for (const std::string& argument : arguments) {
        argv.push_back(argument.c_str());
    }
    const Capture out(std::cout);
    const Capture err(std::cerr);
    const int exitCode = run(static_cast<int>(argv.size()), argv.data());
    return {exitCode, out.text(), err.text()};
}

inline void write(const std::string& name, const std::string& text) {
    std::ofstream(name, std::ios::binary) << text;
}

inline std::string read(const std::filesystem::path& name) {
    std::ifstream file(name, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
}

inline std::vector<std::string> filesHere() {
    std::vector<std::string> names;
    for (const auto& entry : std::filesystem::directory_iterator(".")) {
        names.push_back(entry.path().filename().string());
    }
    std::ranges::sort(names);
    return names;
}

}  // namespace cpp20::compiler::driver
