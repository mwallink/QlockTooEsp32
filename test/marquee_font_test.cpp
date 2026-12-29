// Host test: g++ -std=c++17 test/marquee_font_test.cpp && ./a.out
#include <cstdio>
#include <set>
#include "../include/apps/marqueefont.h"

using namespace qlocktoo::marqueefont;

static int failures = 0;

static void check(bool condition, const char *message) {
    if (!condition) {
        std::printf("FAIL: %s\n", message);
        failures++;
    }
}

int main() {
    const std::string allowed = "abcdefghijklmnopqrstuvwxyz0123456789;:)(-_=+!?<>@#$&{}";
    std::set<uint32_t> characters;
    for (const Glyph &glyph : GLYPHS) {
        check(characters.insert(glyph.character).second, "duplicate glyph");
        bool used = false;
        for (uint8_t row : glyph.rows) {
            check(row < (1 << GLYPH_WIDTH), "glyph row wider than GLYPH_WIDTH");
            used |= row != 0;
        }
        check(used, "empty glyph");
    }
    for (char c : allowed) check(findGlyph(c) != nullptr, "allowed character without glyph");
    check(findGlyph(0x20AC) != nullptr, "euro sign without glyph");
    check(characters.size() == allowed.size() + 1, "glyphs for characters that are not allowed");

    std::string out;
    check(normalize("Hallo :)", out) && out == "HALLO :)", "lowercase is shown as uppercase");
    const std::string euro = "\xE2\x82\xAC";
    check(normalize(euro, out) && out == euro, "euro sign is accepted");
    check(renderColumns(euro).size() > 0, "euro sign renders");
    check(normalize(std::string(MAX_LENGTH, 'a'), out), "maximum length is accepted");
    check(!normalize(std::string(MAX_LENGTH + 1, 'a'), out), "too long text is rejected");
    check(normalize(std::string(MAX_LENGTH - 1, 'a') + euro, out), "maximum counts characters, not UTF-8 bytes");
    check(!normalize(std::string(MAX_LENGTH, 'a') + euro, out), "UTF-8 character beyond maximum is rejected");
    check(!normalize("", out) && !normalize("   ", out), "empty text is rejected");
    for (char c : std::string(".,'\"*/\\%")) check(!normalize(std::string("a") + c, out), "disallowed character is rejected");
    check(!normalize(std::string("a") + "\xC2\xA3", out), "unsupported UTF-8 character is rejected");

    check(renderColumns("A") == renderColumns("a"), "case does not change rendering");
    check(renderColumns("I").size() == 3, "narrow glyphs are trimmed");
    check(renderColumns("AA").size() == 2 * GLYPH_WIDTH + 1, "one blank column between characters");
    check(renderColumns("A A").size() == 2 * GLYPH_WIDTH + SPACE_WIDTH + 2, "space has its own width");

    if (failures) return 1;
    std::printf("marquee font: all checks passed\n");
    return 0;
}
