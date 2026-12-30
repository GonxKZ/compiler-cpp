#pragma once

#include <compiler/common/diagnostics/SourceLocation.h>

#include <cstddef>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace cpp20::compiler::diagnostics {

// Both count from 1. A column is a byte, as in Clang.
struct LineColumn {
    std::uint32_t line = 1;
    std::uint32_t column = 1;
};

// How a text got into the program. An error in that text shows it as a note.
struct ProvenanceNote {
    SourceLocation location;
    std::string message;
};

// Owns the texts of a translation unit. The views it gives last as long as it does.
class SourceManager {
public:
    static constexpr std::size_t MAX_FILE_SIZE = std::size_t{256} << 20;

    struct LoadResult {
        FileId file = 0;      // 0 if the file cannot be read
        std::string problem;  // and why it cannot
    };

    explicit SourceManager(std::size_t maxFileSize = MAX_FILE_SIZE) : maxFileSize_(maxFileSize) {}

    // Reads a file, or whatever else the system can read as one: a pipe does not say its
    // size. `includedAt` is the directive that asks for it, if there is one.
    LoadResult load(const std::filesystem::path& path, SourceLocation includedAt = {});

    // Keeps a text that is not in a file.
    FileId add(std::string name, std::string text, SourceLocation includedAt = {});

    std::string_view name(FileId file) const { return get(file).name; }
    std::string_view text(FileId file) const { return get(file).text; }
    LineColumn position(SourceLocation location) const;
    // The line where a place is, without what ends it.
    std::string_view line(SourceLocation location) const;
    // From the nearest one to the furthest. Nothing for the file of the command line.
    std::vector<ProvenanceNote> provenance(SourceLocation location) const;

private:
    struct File {
        std::string name;
        std::string text;
        SourceLocation includedAt;
        // Where each line starts. Empty until somebody asks for a line.
        mutable std::vector<std::uint32_t> lines;
    };

    const File& get(FileId file) const { return files_.at(file - 1); }
    static const std::vector<std::uint32_t>& linesOf(const File& file);

    std::size_t maxFileSize_;
    // A deque does not move what it has, so the views stay good when more files arrive.
    std::deque<File> files_;
};

}  // namespace cpp20::compiler::diagnostics
