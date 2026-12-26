// ABOUTME: Splits text into at most two lines, breaking at spaces, given a function that measures its width.
// ABOUTME: Pure logic with no display dependency, so host tests can run it against the real font tables.
#ifndef TEXT_WRAP_H
#define TEXT_WRAP_H

#include <functional>
#include <string>

struct TwoLines {
    std::string first;
    std::string second;  // Empty when the text needs only one line.
};

// Puts as many whole words as fit within maxWidth on the first line and the rest on the second. That leaves the
// shortest possible second line, but it can still be too wide; so can a first line that is a single long word.
TwoLines wrapToTwoLines(const std::string& text,
                        int maxWidth,
                        const std::function<int(const std::string&)>& measureWidth);

#endif  // TEXT_WRAP_H
