#pragma once

#include <cstddef>
#include <string_view>

namespace cpp20::compiler::frontend {

// Reads a text without seeing the line splices, which are a `\` and the end of its line. C++
// removes them before anything else, so that they can be in the middle of a word.
//
// It is cheap to copy: that is how to look further ahead.
class Cursor {
public:
    explicit Cursor(std::string_view text, std::size_t offset = 0)
        : text_(text), end_(offset), next_(skipSplices(offset)) {}

    bool atEnd() const { return next_ == text_.size(); }
    // The character that comes, or 0 at the end. A text can also have a 0 inside.
    char peek() const { return atEnd() ? '\0' : text_[next_]; }

    void advance() {
        jumped_ = jumped_ || next_ != end_;
        end_ = next_ + 1;
        next_ = skipSplices(end_);
    }
    bool advanceIf(char expected) {
        if (atEnd() || peek() != expected) {
            return false;
        }
        advance();
        return true;
    }

    // Goes on from another place, further ahead.
    void jumpTo(std::size_t offset) {
        end_ = offset;
        next_ = skipSplices(offset);
        jumped_ = false;
    }

    // Where the character that comes is.
    std::size_t next() const { return next_; }
    // Where the last one that has been read ends, before any splice.
    std::size_t end() const { return end_; }

    // From here on, hasJumped() says whether there has been a splice between two characters.
    void startToken() {
        end_ = next_;
        jumped_ = false;
    }
    bool hasJumped() const { return jumped_; }

private:
    std::size_t skipSplices(std::size_t offset) const {
        while (offset + 1 < text_.size() && text_[offset] == '\\') {
            if (text_[offset + 1] == '\n') {
                offset += 2;
            } else if (text_[offset + 1] == '\r') {
                const bool isPair = offset + 2 < text_.size() && text_[offset + 2] == '\n';
                offset += isPair ? 3 : 2;
            } else {
                break;
            }
        }
        return offset;
    }

    std::string_view text_;
    std::size_t end_;
    std::size_t next_;
    bool jumped_ = false;
};

}  // namespace cpp20::compiler::frontend
