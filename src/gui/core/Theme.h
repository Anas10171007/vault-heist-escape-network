#pragma once

#include <SFML/Graphics/Color.hpp>

struct Theme
{
    // Palette (docs/theme.md)
    static constexpr int BACKGROUND      = 0x050B2E;
    static constexpr int PANEL_FILL      = 0x0B1550;
    static constexpr int MAZE_OUTLINE    = 0x2A5BFF;
    static constexpr int TEXT            = 0xE8ECFF;
    static constexpr int DIM_TEXT        = 0x8FA0D8;
    static constexpr int EDGE_DOT_UNUSED = 0xC9A227;
    static constexpr int WEIGHT_TAG_FILL = 0x050B2E;

    // Vertex states (brief 6.3)
    static constexpr int VERTEX_UNVISITED = 0x7C86A8;
    static constexpr int VERTEX_CURRENT   = 0xFFD400;
    static constexpr int VERTEX_FRONTIER  = 0x2EC8FF;
    static constexpr int VERTEX_VISITED   = 0x2A9D8F;
    static constexpr int VERTEX_ACCEPTED  = 0x3DDC84;
    static constexpr int VERTEX_REJECTED  = 0xFF4D5E;

    // Edge states
    static constexpr int EDGE_UNUSED    = 0xC9A227;
    static constexpr int EDGE_CURRENT   = 0xFFD400;
    static constexpr int EDGE_CANDIDATE = 0x2EC8FF;
    static constexpr int EDGE_ACCEPTED  = 0x3DDC84;
    static constexpr int EDGE_REJECTED  = 0xFF4D5E;

    // State ids (static constexpr int, no enums)
    static constexpr int NORMAL   = 0;
    static constexpr int CURRENT  = 1;
    static constexpr int FRONTIER = 2;
    static constexpr int VISITED  = 3;
    static constexpr int ACCEPTED = 4;
    static constexpr int REJECTED = 5;
    static constexpr int STATE_COUNT = 6;

    // Edge dot diameters, x-mark and spacings
    static constexpr int DOT_SMALL       = 4;
    static constexpr int DOT_MEDIUM      = 6;
    static constexpr int DOT_LARGE       = 8;
    static constexpr int MARK_X          = 8;
    static constexpr int GAP_UNUSED      = 16;
    static constexpr int GAP_CURRENT     = 16;
    static constexpr int GAP_CANDIDATE   = 32;
    static constexpr int GAP_ACCEPTED    = 16;
    static constexpr int GAP_REJECTED    = 20;
    static constexpr int ARROWHEAD       = 12;
    static constexpr int PARALLEL_OFFSET = 10;

    // Sprites
    static constexpr int SPRITE_GRID  = 12;
    static constexpr int SPRITE_SCALE = 4;
    static constexpr int SPRITE_SIZE  = 48;
    static constexpr int BEVEL        = 1;

    // Typography
    static constexpr int FONT_TAG          = 8;
    static constexpr int MIN_READ_SIZE     = 16;
    static constexpr int FONT_PANEL_BODY   = 16;
    static constexpr int FONT_HEADING      = 24;
    static constexpr int FONT_SCREEN_TITLE = 32;
    static constexpr int FONT_MENU_TITLE   = 48;

    // Layout
    static constexpr int WINDOW_WIDTH  = 1280;
    static constexpr int WINDOW_HEIGHT = 720;

    static constexpr const char* FONT_REGULAR = "assets/fonts/Silkscreen-Regular.ttf";
    static constexpr const char* FONT_BOLD    = "assets/fonts/Silkscreen-Bold.ttf";
    static constexpr const char* ALLOWED_CHARS =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 +-:/.,()>";

    static sf::Color color(int rgb);
    static sf::Color stateColor(int state);
    static const char* stateTag(int state);
};
