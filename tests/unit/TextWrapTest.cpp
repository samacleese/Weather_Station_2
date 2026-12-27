// ABOUTME: Host unit tests for wrapToTwoLines().
// ABOUTME: Also checks that real weather.gov descriptions fit two lines, using the firmware's own font table.
#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <string>

#include "display/TextWrap.h"

// The font header expects these from Adafruit GFX, which doesn't build on the host. Same fields as gfxfont.h.
#define PROGMEM
struct GFXglyph {
    uint16_t bitmapOffset;
    uint8_t width, height, xAdvance;
    int8_t xOffset, yOffset;
};
struct GFXfont {
    uint8_t* bitmap;
    GFXglyph* glyph;
    uint8_t first, last, yAdvance;
};
#include "../../assets/fonts/Roboto_Light.h"

static int characterCount(const std::string& text) { return static_cast<int>(text.size()); }

// ── Line breaking ───────────────────────────────────────────────────────────

TEST(WrapToTwoLinesTest, TextThatFitsStaysOnOneLine) {
    TwoLines lines = wrapToTwoLines("Light Snow", 10, characterCount);
    EXPECT_EQ(lines.first, "Light Snow");
    EXPECT_EQ(lines.second, "");
}

TEST(WrapToTwoLinesTest, FirstLineTakesAsManyWordsAsFit) {
    TwoLines lines = wrapToTwoLines("Light Snow and Fog", 14, characterCount);
    EXPECT_EQ(lines.first, "Light Snow and");
    EXPECT_EQ(lines.second, "Fog");
}

TEST(WrapToTwoLinesTest, BreaksBeforeTheWordThatDoesNotFit) {
    TwoLines lines = wrapToTwoLines("Light Snow and Fog", 13, characterCount);
    EXPECT_EQ(lines.first, "Light Snow");
    EXPECT_EQ(lines.second, "and Fog");
}

TEST(WrapToTwoLinesTest, TextTooLongForTwoLinesKeepsTheRestOnTheSecond) {
    TwoLines lines = wrapToTwoLines("Light Snow and Fog and Hail", 10, characterCount);
    EXPECT_EQ(lines.first, "Light Snow");
    EXPECT_EQ(lines.second, "and Fog and Hail");
}

TEST(WrapToTwoLinesTest, FirstWordTooWideStillGetsItsOwnLine) {
    TwoLines lines = wrapToTwoLines("Thunderstorms and Rain", 5, characterCount);
    EXPECT_EQ(lines.first, "Thunderstorms");
    EXPECT_EQ(lines.second, "and Rain");
}

TEST(WrapToTwoLinesTest, SingleWordTooWideStaysWhole) {
    TwoLines lines = wrapToTwoLines("Thunderstorms", 5, characterCount);
    EXPECT_EQ(lines.first, "Thunderstorms");
    EXPECT_EQ(lines.second, "");
}

TEST(WrapToTwoLinesTest, EmptyTextGivesEmptyLines) {
    TwoLines lines = wrapToTwoLines("", 5, characterCount);
    EXPECT_EQ(lines.first, "");
    EXPECT_EQ(lines.second, "");
}

// ── Real descriptions in the real font ──────────────────────────────────────

// From the description's x (50 in layout.json) to the right edge of the 1200 px screen.
static const int DESCRIPTION_WIDTH = 1150;

// Right edge of the text relative to the cursor, which is what GFX compares with the screen edge.
static int widthAt104(const std::string& text) {
    int cursor = 0, right = 0;
    for (char c : text) {
        const GFXglyph& glyph = Roboto_Light_104.glyph[c - Roboto_Light_104.first];
        right = std::max(right, cursor + glyph.xOffset + glyph.width);
        cursor += glyph.xAdvance;
    }
    return right;
}

TEST(WrapToTwoLinesTest, LongestObservedDescriptionSplitsNearTheMiddle) {
    TwoLines lines = wrapToTwoLines("Light Snow and Fog and Light Low Drifting Snow", DESCRIPTION_WIDTH, widthAt104);
    EXPECT_EQ(lines.first, "Light Snow and Fog and");
    EXPECT_EQ(lines.second, "Light Low Drifting Snow");
}

TEST(WrapToTwoLinesTest, EveryObservedDescriptionFitsTwoLines) {
    std::ifstream file(FIXTURE_DIR "/observed_descriptions.txt");
    int count = 0;
    std::string description;
    while (std::getline(file, description)) {
        count++;
        TwoLines lines = wrapToTwoLines(description, DESCRIPTION_WIDTH, widthAt104);
        EXPECT_LE(widthAt104(lines.first), DESCRIPTION_WIDTH) << description;
        EXPECT_LE(widthAt104(lines.second), DESCRIPTION_WIDTH) << description;
    }
    EXPECT_GT(count, 50) << "fixture missing or truncated";
}
