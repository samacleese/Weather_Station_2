// ABOUTME: Splits text into at most two lines, breaking at spaces, given a function that measures its width.
// ABOUTME: Pure logic with no display dependency, so host tests can run it against the real font tables.
#include "TextWrap.h"

TwoLines wrapToTwoLines(const std::string& text,
                        int maxWidth,
                        const std::function<int(const std::string&)>& measureWidth) {
    if (measureWidth(text) <= maxWidth) return {text, ""};

    size_t breakAt = text.find(' ');
    if (breakAt == std::string::npos) return {text, ""};

    size_t next = text.find(' ', breakAt + 1);
    while (next != std::string::npos && measureWidth(text.substr(0, next)) <= maxWidth) {
        breakAt = next;
        next = text.find(' ', breakAt + 1);
    }
    return {text.substr(0, breakAt), text.substr(breakAt + 1)};
}
