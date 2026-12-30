#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/utils/Utf8.h>

#include <algorithm>
#include <format>
#include <ostream>
#include <string>

namespace cpp20::compiler::diagnostics {

namespace {

constexpr std::string_view RED = "\x1B[1;31m";
constexpr std::string_view GREEN = "\x1B[1;32m";
constexpr std::string_view YELLOW = "\x1B[1;33m";
constexpr std::string_view CYAN = "\x1B[1;36m";
constexpr std::string_view NO_COLOR = "\x1B[0m";

// Of a longer line, only what is this near the mark: a program can write one of megabytes.
constexpr std::size_t BYTES_AROUND_THE_MARK = 100;

// A terminal obeys the first ones. The others change the order in which it shows the text,
// and the line would not look like what the compiler has read.
bool isControl(char32_t character) {
    return character < 0x20 || (character >= 0x7F && character < 0xA0) ||
           (character >= 0x202A && character <= 0x202E) ||
           (character >= 0x2066 && character <= 0x2069);
}

struct Written {
    std::size_t bytes;    // of the text it comes from
    std::size_t columns;  // of the terminal
};

// Adds the first character of a text. The program can come from anybody: what is not a letter
// that a terminal shows comes out as <1B>.
Written writeCharacter(std::string_view text, std::string& output) {
    const utils::Utf8Character character = utils::decodeUtf8(text);
    if (character.length != 0 && !isControl(character.value)) {
        output += text.substr(0, character.length);
        return {character.length, 1};
    }
    output += std::format("<{:02X}>", static_cast<unsigned char>(text[0]));
    return {1, 4};
}

std::string printable(std::string_view text) {
    std::string output;
    while (!text.empty()) {
        text.remove_prefix(writeCharacter(text, output).bytes);
    }
    return output;
}

}  // namespace

void DiagnosticEngine::error(DiagnosticCode code, SourceLocation location,
                             std::string_view message) {
    ++errors_;
    lastWasHidden_ = options_.errorLimit != 0 && errors_ > options_.errorLimit;
    write(Level::Error, code, location, message);
}

void DiagnosticEngine::warning(DiagnosticCode code, SourceLocation location,
                               std::string_view message) {
    lastWasHidden_ = false;
    write(Level::Warning, code, location, message);
}

void DiagnosticEngine::note(SourceLocation location, std::string_view message) {
    write(Level::Note, {}, location, message);
}

void DiagnosticEngine::unsupported(DiagnosticCode code, SourceLocation location,
                                   std::string_view feature) {
    error(code, location, std::format("característica no admitida: {}", feature));
}

void DiagnosticEngine::finish() {
    if (options_.errorLimit != 0 && errors_ > options_.errorLimit) {
        output_ << std::format("cpp20-compiler: errores que no se enseñan: {} (el límite es {})\n",
                               errors_ - options_.errorLimit, options_.errorLimit);
    }
}

void DiagnosticEngine::write(Level level, DiagnosticCode code, SourceLocation location,
                             std::string_view message) {
    if (lastWasHidden_) {
        return;
    }

    if (location.file == 0) {
        output_ << "cpp20-compiler";
    } else {
        const auto [line, column] = sources_.position(location);
        output_ << printable(sources_.name(location.file)) << ':' << line << ':' << column;
    }

    const std::string_view word = level == Level::Error     ? "error:"
                                  : level == Level::Warning ? "aviso:"
                                                            : "nota:";
    const std::string_view color = level == Level::Error     ? RED
                                   : level == Level::Warning ? YELLOW
                                                             : CYAN;
    if (options_.color) {
        output_ << ": " << color << word << NO_COLOR << ' ';
    } else {
        output_ << ": " << word << ' ';
    }
    output_ << printable(message);
    if (level != Level::Note) {
        output_ << std::format(" [{}{}]", level == Level::Error ? 'E' : 'A',
                               static_cast<unsigned>(code));
    }
    output_ << '\n';

    if (location.file == 0) {
        return;
    }
    writeLine(location);
    if (level != Level::Note) {
        for (const ProvenanceNote& step : sources_.provenance(location)) {
            note(step.location, step.message);
        }
    }
}

void DiagnosticEngine::writeLine(SourceLocation location) {
    const std::string_view line = sources_.line(location);
    const std::size_t mark = sources_.position(location).column - 1;

    std::size_t begin = 0;
    std::size_t end = line.size();
    if (line.size() > 2 * BYTES_AROUND_THE_MARK) {
        begin = mark - std::min(mark, BYTES_AROUND_THE_MARK);
        // Not in the middle of a character.
        while (begin != 0 && begin < mark && (line[begin] & 0xC0) == 0x80) {
            ++begin;
        }
        end = std::min(line.size(), mark + BYTES_AROUND_THE_MARK);
    }

    std::string text = begin == 0 ? "" : "...";
    std::string padding(text.size(), ' ');
    for (std::size_t i = begin; i < end;) {
        Written written{1, 1};
        if (line[i] == '\t') {
            text += '\t';
        } else {
            written = writeCharacter(line.substr(i), text);
        }
        // The mark goes under the same tabs, whatever their width is.
        if (i + written.bytes <= mark) {
            padding.append(written.columns, line[i] == '\t' ? '\t' : ' ');
        }
        i += written.bytes;
    }
    if (end != line.size()) {
        text += "...";
    }

    output_ << text << '\n' << padding;
    if (options_.color) {
        output_ << GREEN << '^' << NO_COLOR << '\n';
    } else {
        output_ << "^\n";
    }
}

}  // namespace cpp20::compiler::diagnostics
