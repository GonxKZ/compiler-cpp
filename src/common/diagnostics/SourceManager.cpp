#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/common/utils/FileUtils.h>

#include <algorithm>
#include <cerrno>
#include <format>
#include <fstream>
#include <system_error>
#include <utility>

namespace cpp20::compiler::diagnostics {

namespace {

// Visual Studio writes it at the start of a file. It is not part of the program.
constexpr std::string_view UTF8_MARK = "\xEF\xBB\xBF";

}  // namespace

SourceManager::LoadResult SourceManager::load(const std::filesystem::path& path,
                                              SourceLocation includedAt) {
    std::error_code ignored;
    if (std::filesystem::is_directory(path, ignored)) {
        return {.problem = "es una carpeta"};
    }

    errno = 0;
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        return {.problem = utils::describe({errno, std::generic_category()})};
    }

    std::string text;
    std::vector<char> chunk(std::size_t{64} << 10);
    while (input) {
        input.read(chunk.data(), static_cast<std::streamsize>(chunk.size()));
        const auto count = static_cast<std::size_t>(input.gcount());
        // Before keeping it: what does not end, such as /dev/zero, would fill the memory.
        if (count > maxFileSize_ - text.size()) {
            return {.problem = std::format("pasa del límite de {} MB", maxFileSize_ >> 20)};
        }
        text.append(chunk.data(), count);
    }
    if (input.bad()) {
        return {.problem = utils::describe({errno, std::generic_category()})};
    }

    if (text.starts_with(UTF8_MARK)) {
        text.erase(0, UTF8_MARK.size());
    }
    return {add(path.string(), std::move(text), includedAt), ""};
}

FileId SourceManager::add(std::string name, std::string text, SourceLocation includedAt) {
    files_.push_back({std::move(name), std::move(text), includedAt, {}});
    return static_cast<FileId>(files_.size());
}

const std::vector<std::uint32_t>& SourceManager::linesOf(const File& file) {
    if (file.lines.empty()) {
        file.lines.push_back(0);
        const std::string& text = file.text;
        for (std::size_t i = 0; i < text.size(); ++i) {
            // A line ends with \n, with \r\n or with \r on its own.
            const bool isPair = text[i] == '\r' && i + 1 < text.size() && text[i + 1] == '\n';
            if (text[i] == '\n' || (text[i] == '\r' && !isPair)) {
                file.lines.push_back(static_cast<std::uint32_t>(i + 1));
            }
        }
    }
    return file.lines;
}

LineColumn SourceManager::position(SourceLocation location) const {
    const std::vector<std::uint32_t>& lines = linesOf(get(location.file));
    const auto next = std::ranges::upper_bound(lines, location.offset);
    return {.line = static_cast<std::uint32_t>(next - lines.begin()),
            .column = location.offset - *(next - 1) + 1};
}

std::string_view SourceManager::line(SourceLocation location) const {
    std::string_view line = text(location.file);
    line.remove_prefix(location.offset + 1 - position(location).column);
    return line.substr(0, line.find_first_of("\r\n"));
}

std::vector<ProvenanceNote> SourceManager::provenance(SourceLocation location) const {
    std::vector<ProvenanceNote> notes;
    for (SourceLocation at = get(location.file).includedAt; at.file != 0;
         at = get(at.file).includedAt) {
        notes.push_back({at, "incluido desde aquí"});
    }
    return notes;
}

}  // namespace cpp20::compiler::diagnostics
