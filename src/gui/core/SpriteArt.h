#pragma once

#include <SFML/Graphics/Color.hpp>

#include "gui/core/PixelSprite.h"
#include "gui/core/Theme.h"

struct ChomperBuf {

    char cells[12][13];
    const char* rows[12];
};

struct SpriteArt {

    static constexpr int RIGHT = 0;
    static constexpr int DOWN = 1;
    static constexpr int LEFT = 2;
    static constexpr int UP = 3;

    static constexpr const char* const spookAsleep[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBBBBBB.", ".BBBBBBBBBB.",
        ".BBBBBBBBBB.", ".BBKKBBKKBB.", ".BBBBBBBBBB.", ".BBBBBBBBBB.",
        ".BBBBBBBBBB.", ".BBBBBBBBBB.", ".BBB.BB.BBB.", ".B...BB...B."
    };
    static constexpr const char* const spookWide[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBBBBBB.", ".BBWWBBWWBB.",
        ".BBWWBBWWBB.", ".BBWKBBWKBB.", ".BBBBBBBBBB.", ".BBBBBBBBBB.",
        ".BBBBBBBBBB.", ".BBBBBBBBBB.", ".BBB.BB.BBB.", ".B...BB...B."
    };
    static constexpr const char* const spookHalf[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBBBBBB.", ".BBBBBBBBBB.",
        ".BBKKBBKKBB.", ".BBWKBBWKBB.", ".BBBBBBBBBB.", ".BBBBBBBBBB.",
        ".BBBBBBBBBB.", ".BBBBBBBBBB.", ".BBB.BB.BBB.", ".B...BB...B."
    };
    static constexpr const char* const spookHappy[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBBBBBB.", ".BBBBBBBBBB.",
        ".BBKBBBBKBB.", ".BKBKBBKBKB.", ".BBBBBBBBBB.", ".BBBKBBKBBB.",
        ".BBBBKKBBBB.", ".BBBBBBBBBB.", ".BBB.BB.BBB.", ".B...BB...B."
    };
    static constexpr const char* const spookCross[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBBBBBB.", ".BKBKBBKBKB.",
        ".BBKBBBBKBB.", ".BKBKBBKBKB.", ".BBBBBBBBBB.", ".BBBBBBBBBB.",
        ".BBBBBBBBBB.", ".BBBBBBBBBB.", ".BBB.BB.BBB.", ".B...BB...B."
    };

    static constexpr const char* const chomper0[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBKBBBB.", "BBBBBBBBBBBB",
        "BBBBBBBBBBBB", "BBBBBBBBBBBB", "BBBBBBBBBBBB", "BBBBBBBBBBBB",
        "BBBBBBBBBBBB", ".BBBBBBBBBB.", "..BBBBBBBB..", "...BBBBBB..."
    };
    static constexpr const char* const chomper1[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBKBBBB.", "BBBBBBBBBBBB",
        "BBBBBBBBBBBB", "BBBBBBBBB...", "BBBBBBBBB...", "BBBBBBBBBBBB",
        "BBBBBBBBBBBB", ".BBBBBBBBBB.", "..BBBBBBBB..", "...BBBBBB..."
    };
    static constexpr const char* const chomper2[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBKBBBB.", "BBBBBBBBBBBB",
        "BBBBBBBB....", "BBBBBB......", "BBBBBB......", "BBBBBBBB....",
        "BBBBBBBBBBBB", ".BBBBBBBBBB.", "..BBBBBBBB..", "...BBBBBB..."
    };
    static constexpr const char* const chomper3[12] = {
        "...BBBBBB...", "..BBBBBBBB..", ".BBBBBKBBBB.", "BBBBBBBBB...",
        "BBBBBBB.....", "BBBBB.......", "BBBBB.......", "BBBBBBB.....",
        "BBBBBBBBB...", ".BBBBBBBBBB.", "..BBBBBBBB..", "...BBBBBB..."
    };

    static const char* const* spookRows(int state);
    static const char* const* chomperRows(int frame, int dir, ChomperBuf& buf);

    static void appendSpook(sf::VertexArray& va, int state, sf::Color bodyColor,
                            float x, float y, int scale);
    static void appendChomper(sf::VertexArray& va, int frame, int dir,
                              sf::Color bodyColor, float x, float y, int scale);
    static void appendVertex(sf::VertexArray& va, int state,
                             float x, float y, int scale, int frame, int dir);

private:
    static const char* const* frameRows(int frame);
    static SpritePalette palette(sf::Color body);
};
