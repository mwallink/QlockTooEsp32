#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace qlocktoo {
namespace marqueefont {
constexpr uint8_t GLYPH_HEIGHT = 7;
constexpr uint8_t GLYPH_WIDTH = 5;
constexpr size_t MAX_LENGTH = 30;
constexpr uint8_t SPACE_WIDTH = 3;

struct Glyph {
    uint32_t character;
    // Top row first; per row the highest of the GLYPH_WIDTH bits is the leftmost column.
    uint8_t rows[GLYPH_HEIGHT];
};

constexpr Glyph GLYPHS[] = {
    {'A', {0b01110, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001}},
    {'B', {0b11110, 0b10001, 0b10001, 0b11110, 0b10001, 0b10001, 0b11110}},
    {'C', {0b01110, 0b10001, 0b10000, 0b10000, 0b10000, 0b10001, 0b01110}},
    {'D', {0b11110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b11110}},
    {'E', {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b11111}},
    {'F', {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b10000}},
    {'G', {0b01110, 0b10001, 0b10000, 0b10111, 0b10001, 0b10001, 0b01111}},
    {'H', {0b10001, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001}},
    {'I', {0b01110, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110}},
    {'J', {0b00111, 0b00010, 0b00010, 0b00010, 0b00010, 0b10010, 0b01100}},
    {'K', {0b10001, 0b10010, 0b10100, 0b11000, 0b10100, 0b10010, 0b10001}},
    {'L', {0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b11111}},
    {'M', {0b10001, 0b11011, 0b10101, 0b10101, 0b10001, 0b10001, 0b10001}},
    {'N', {0b10001, 0b10001, 0b11001, 0b10101, 0b10011, 0b10001, 0b10001}},
    {'O', {0b01110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01110}},
    {'P', {0b11110, 0b10001, 0b10001, 0b11110, 0b10000, 0b10000, 0b10000}},
    {'Q', {0b01110, 0b10001, 0b10001, 0b10001, 0b10101, 0b10010, 0b01101}},
    {'R', {0b11110, 0b10001, 0b10001, 0b11110, 0b10100, 0b10010, 0b10001}},
    {'S', {0b01111, 0b10000, 0b10000, 0b01110, 0b00001, 0b00001, 0b11110}},
    {'T', {0b11111, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100}},
    {'U', {0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01110}},
    {'V', {0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01010, 0b00100}},
    {'W', {0b10001, 0b10001, 0b10001, 0b10101, 0b10101, 0b10101, 0b01010}},
    {'X', {0b10001, 0b10001, 0b01010, 0b00100, 0b01010, 0b10001, 0b10001}},
    {'Y', {0b10001, 0b10001, 0b10001, 0b01010, 0b00100, 0b00100, 0b00100}},
    {'Z', {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b10000, 0b11111}},
    {'0', {0b01110, 0b10001, 0b10011, 0b10101, 0b11001, 0b10001, 0b01110}},
    {'1', {0b00100, 0b01100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110}},
    {'2', {0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b01000, 0b11111}},
    {'3', {0b11111, 0b00010, 0b00100, 0b00010, 0b00001, 0b10001, 0b01110}},
    {'4', {0b00010, 0b00110, 0b01010, 0b10010, 0b11111, 0b00010, 0b00010}},
    {'5', {0b11111, 0b10000, 0b11110, 0b00001, 0b00001, 0b10001, 0b01110}},
    {'6', {0b00110, 0b01000, 0b10000, 0b11110, 0b10001, 0b10001, 0b01110}},
    {'7', {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b01000, 0b01000}},
    {'8', {0b01110, 0b10001, 0b10001, 0b01110, 0b10001, 0b10001, 0b01110}},
    {'9', {0b01110, 0b10001, 0b10001, 0b01111, 0b00001, 0b00010, 0b01100}},
    {';', {0b00000, 0b01100, 0b01100, 0b00000, 0b01100, 0b00100, 0b01000}},
    {':', {0b00000, 0b01100, 0b01100, 0b00000, 0b01100, 0b01100, 0b00000}},
    {')', {0b01000, 0b00100, 0b00010, 0b00010, 0b00010, 0b00100, 0b01000}},
    {'(', {0b00010, 0b00100, 0b01000, 0b01000, 0b01000, 0b00100, 0b00010}},
    {'-', {0b00000, 0b00000, 0b00000, 0b11111, 0b00000, 0b00000, 0b00000}},
    {'_', {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b11111}},
    {'=', {0b00000, 0b00000, 0b11111, 0b00000, 0b11111, 0b00000, 0b00000}},
    {'+', {0b00000, 0b00100, 0b00100, 0b11111, 0b00100, 0b00100, 0b00000}},
    {'!', {0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b00000, 0b00100}},
    {'?', {0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b00000, 0b00100}},
    {'<', {0b00010, 0b00100, 0b01000, 0b10000, 0b01000, 0b00100, 0b00010}},
    {'>', {0b01000, 0b00100, 0b00010, 0b00001, 0b00010, 0b00100, 0b01000}},
    {'@', {0b01110, 0b10001, 0b10111, 0b10101, 0b10111, 0b10000, 0b01110}},
    {'#', {0b01010, 0b01010, 0b11111, 0b01010, 0b11111, 0b01010, 0b01010}},
    {'$', {0b00100, 0b01111, 0b10100, 0b01110, 0b00101, 0b11110, 0b00100}},
    {'&', {0b01100, 0b10010, 0b10100, 0b01000, 0b10101, 0b10010, 0b01101}},
    {'{', {0b00010, 0b00100, 0b00100, 0b01000, 0b00100, 0b00100, 0b00010}},
    {'}', {0b01000, 0b00100, 0b00100, 0b00010, 0b00100, 0b00100, 0b01000}},
    {0x20AC, {0b01110, 0b10000, 0b11110, 0b10000, 0b11110, 0b00100, 0b00000}},
};

inline char toUpper(char c) {
    return c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c;
}

inline const Glyph *findGlyph(uint32_t c) {
    if (c <= 0x7F) c = toUpper(static_cast<char>(c));
    for (const Glyph &glyph : GLYPHS) {
        if (glyph.character == c) return &glyph;
    }
    return nullptr;
}

inline bool decodeCharacter(const std::string &text, size_t &index, uint32_t &character) {
    const uint8_t first = static_cast<uint8_t>(text[index]);
    if (first < 0x80) {
        character = first;
        index++;
        return true;
    }
    if (first == 0xE2 && index + 2 < text.size() &&
        static_cast<uint8_t>(text[index + 1]) == 0x82 &&
        static_cast<uint8_t>(text[index + 2]) == 0xAC) {
        character = 0x20AC;
        index += 3;
        return true;
    }
    return false;
}

inline bool isAllowed(uint32_t c) {
    return c == ' ' || findGlyph(c) != nullptr;
}

// Accepts 1..MAX_LENGTH allowed characters with at least one visible one; out receives uppercase ASCII.
inline bool normalize(const std::string &text, std::string &out) {
    if (text.empty()) return false;
    bool visible = false;
    size_t characterCount = 0;
    size_t index = 0;
    out.clear();
    while (index < text.size()) {
        size_t start = index;
        uint32_t c;
        if (!decodeCharacter(text, index, c) || !isAllowed(c) || ++characterCount > MAX_LENGTH) return false;
        visible |= c != ' ';
        if (c == 0x20AC) out.append(text, start, index - start);
        else out += toUpper(static_cast<char>(c));
    }
    return visible;
}

// Column bitmasks (bit 0 is the top row) with one empty column between characters.
// Glyphs are trimmed to their used columns, so narrow characters take less space.
inline std::vector<uint8_t> renderColumns(const std::string &text) {
    std::vector<uint8_t> columns;
    size_t index = 0;
    size_t characterCount = 0;
    while (index < text.size()) {
        uint32_t character;
        if (!decodeCharacter(text, index, character)) break;
        if (characterCount++ > 0) columns.push_back(0);
        const Glyph *glyph = findGlyph(character);
        if (!glyph) {
            columns.insert(columns.end(), SPACE_WIDTH, 0);
            continue;
        }
        uint8_t glyphColumns[GLYPH_WIDTH] = {};
        for (uint8_t row = 0; row < GLYPH_HEIGHT; row++) {
            for (uint8_t column = 0; column < GLYPH_WIDTH; column++) {
                if (glyph->rows[row] & (1 << (GLYPH_WIDTH - 1 - column))) glyphColumns[column] |= 1 << row;
            }
        }
        uint8_t first = 0, last = GLYPH_WIDTH - 1;
        while (first < last && !glyphColumns[first]) first++;
        while (last > first && !glyphColumns[last]) last--;
        columns.insert(columns.end(), glyphColumns + first, glyphColumns + last + 1);
    }
    return columns;
}
}
}
