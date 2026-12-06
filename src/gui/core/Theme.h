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

    static constexpr int PANEL2_FILL    = 0x14102E;
    static constexpr int CANVAS_FILL    = 0x070818;
    static constexpr int CANVAS_GRID    = 0x161335;
    static constexpr int ACCENT_MAGENTA = 0xFF5CC8;
    static constexpr int ACCENT_TEAL    = 0x2A9D8F;
    static constexpr int ACCENT_ORANGE  = 0xFF9A3D;
    static constexpr int ACCENT_PURPLE  = 0x8F6BFF;
    static constexpr int ACCENT_GOLD    = 0xFFD400;
    static constexpr int SKY_TOP        = 0x050B2E;
    static constexpr int SKY_MID        = 0x3A1470;
    static constexpr int SKY_HORIZON    = 0xC2308A;
    static constexpr int SKY_BOTTOM     = 0x2A1060;

    static constexpr int RAINBOW0 = 0xFF4D5E;
    static constexpr int RAINBOW1 = 0xFF9A3D;
    static constexpr int RAINBOW2 = 0xFFD400;
    static constexpr int RAINBOW3 = 0x3DDC84;
    static constexpr int RAINBOW4 = 0x2EC8FF;
    static constexpr int RAINBOW5 = 0x5B6CFF;
    static constexpr int RAINBOW6 = 0xB66BFF;

    static constexpr int CLOUD_SHADOW = 0x1A1040;
    static constexpr int FLOOR_BACK   = 0x1A1040;
    static constexpr int FLOOR_MID    = 0x24166A;
    static constexpr int FLOOR_FRONT  = 0x2F1F8F;
    static constexpr int SKYLINE_FAR  = 0x1B0F4A;
    static constexpr int SKYLINE_NEAR = 0x120A33;
    static constexpr int WHITE        = 0xFFFFFF;
    static constexpr int BLACK        = 0x000000;

    static constexpr int DIM_ALPHA       = 150;
    static constexpr int STRIP_ALPHA     = 200;
    static constexpr int RAINBOW_ALPHA   = 215;
    static constexpr int SUN_GLOW_ALPHA0 = 60;
    static constexpr int SUN_GLOW_ALPHA1 = 40;
    static constexpr int SUN_GLOW_ALPHA2 = 24;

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

    static constexpr int STAR_EMPTY        = 0x5A5F7A;
    static constexpr int STAR_GRID         = 5;
    static constexpr int STAR_GRID7        = 7;
    static constexpr int STAR_SCALE        = 8;
    static constexpr int STAR_SPACING      = 64;
    static constexpr int RESULT_STAR_SPACING = 96;
    static constexpr int STAR_MAX          = 3;
    static constexpr int STAR_POP_MS       = 250;
    static constexpr int EXPLANATION_LINES = 6;
    static constexpr int LEGEND_COLUMNS    = 3;

    static constexpr int RESULT_CARD_X        = 260;
    static constexpr int RESULT_CARD_Y        = 130;
    static constexpr int RESULT_CARD_W        = 760;
    static constexpr int RESULT_CARD_H        = 460;
    static constexpr int RESULT_CARD_PAD      = 24;
    static constexpr int RESULT_CARD_BORDER   = 2;
    static constexpr int RESULT_CARD_SHADOW   = 4;
    static constexpr int RESULT_CARD_SHADE    = 0x07051C;
    static constexpr int RESULT_BANNER_SIZE  = 48;
    static constexpr int RESULT_BANNER_SMALL = 32;
    static constexpr int RESULT_BANNER_MS    = 300;
    static constexpr int RESULT_BANNER_STEPS = 3;
    static constexpr int RESULT_BANNER_BOUNCE = 16;
    static constexpr int RESULT_INSET_MARGIN = 16;
    static constexpr int RESULT_BUTTON_Y     = 610;
    static constexpr int RESULT_ROW_STEP     = 32;
    static constexpr int RESULT_SPARKLE_COUNT = 8;
    static constexpr int RESULT_SPARKLE_SIZE  = 4;
    static constexpr int RESULT_SPARKLE_REACH = 32;
    static constexpr int RESULT_SPARKLE_MS    = 400;
    static constexpr int RESULT_SPARKLE_STEPS = 4;
    static constexpr int RESULT_CONFETTI_COUNT = 60;
    static constexpr int RESULT_CONFETTI_SIZE  = 8;
    static constexpr int RESULT_CONFETTI_MIN_SPEED = 80;
    static constexpr int RESULT_CONFETTI_SPEED_SPAN = 80;
    static constexpr int RESULT_CONFETTI_SWAY = 8;
    static constexpr int RESULT_CONFETTI_WRAP = 16;
    static constexpr int RESULT_CONFETTI_STEP_MS = 250;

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
