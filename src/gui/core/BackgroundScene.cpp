#include "gui/core/BackgroundScene.h"

#include "gui/core/PixelSprite.h"
#include "gui/core/SpriteArt.h"
#include "gui/core/Theme.h"

#include <SFML/Graphics/VertexArray.hpp>

#include <cmath>
#include <cstddef>
#include <cstdint>

struct BackgroundArt {

    static constexpr int SKY_BANDS = 16;
    static constexpr int SKY_MID_PERCENT = 60;

    static constexpr int STAR_COUNT = 40;
    static constexpr int STAR_SIZE = 4;
    static constexpr int STAR_ALPHA[4] = {255, 140, 50, 140};

    static constexpr int SUN_GRID = 12;
    static constexpr int SUN_SCALE = 10;
    static constexpr int SUN_X = 940;
    static constexpr int SUN_Y = 200;
    static constexpr const char* const SUN[SUN_GRID] = {
        "....BBBB....",
        "..BBBBBBBB..",
        ".BBBBBBBBBB.",
        ".BBBBBBBBBB.",
        "BBBBBBBBBBBB",
        "BBBBBBBBBBBB",
        "BBBBBBBBBBBB",
        "BBBBBBBBBBBB",
        ".BBBBBBBBBB.",
        ".BBBBBBBBBB.",
        "..BBBBBBBB..",
        "....BBBB...."
    };

    static constexpr int GLOW_RINGS = 3;
    static constexpr int GLOW_BASE = 72;
    static constexpr int GLOW_GAP = 12;
    static constexpr int GLOW_THICKNESS = 8;
    static constexpr int GLOW_STEP = 8;

    static constexpr int RAINBOW_BANDS = 7;
    static constexpr int RAINBOW_BAND_HEIGHT = 28;
    static constexpr int RAINBOW_EDGE_HEIGHT = 2;
    static constexpr int RAINBOW_STEP = 8;
    static constexpr int RAINBOW_BASE_Y = 40;
    static constexpr int RAINBOW_AMPLITUDE = 100;

    static constexpr int SPARKLE_COUNT = 24;
    static constexpr int SPARKLE_ARM = 3;
    static constexpr int SPARKLE_THICK = 2;
    static constexpr int SPARKLE_ALPHA[4] = {220, 150, 80, 20};

    static constexpr int CLOUD_WIDTH = 12;
    static constexpr int CLOUD_HEIGHT = 6;

    static constexpr const char* const CLOUD_A[CLOUD_HEIGHT] = {
        "...BBBB.....",
        "..BBBBBB....",
        ".BBBBBBBBBB.",
        "BBBBBBBBBBBB",
        ".BBBBBBBBBB.",
        "..BBBBBB...."
    };

    static constexpr const char* const CLOUD_B[CLOUD_HEIGHT] = {
        "....BBBB....",
        "...BBBBBB...",
        "..BBBBBBBB..",
        ".BBBBBBBBBB.",
        "BBBBBBBBBBBB",
        ".BBBBBBBBBB."
    };

    static constexpr const char* const CLOUD_C[CLOUD_HEIGHT] = {
        "..BBBBBB....",
        ".BBBBBBBB...",
        "BBBBBBBBBB..",
        "BBBBBBBBBBBB",
        ".BBBBBBBBBB.",
        "...BBBBBB..."
    };

    static constexpr int FAR_COUNT = 4;
    static constexpr int FAR_SCALE = 3;
    static constexpr int FAR_SPEED = 8;
    static constexpr int FAR_X[FAR_COUNT] = {40, 360, 720, 1040};
    static constexpr int FAR_Y[FAR_COUNT] = {40, 64, 48, 32};

    static constexpr int MID_COUNT = 3;
    static constexpr int MID_SCALE = 4;
    static constexpr int MID_SPEED = 16;
    static constexpr int MID_X[MID_COUNT] = {120, 520, 920};
    static constexpr int MID_Y[MID_COUNT] = {112, 136, 120};

    static constexpr int NEAR_COUNT = 2;
    static constexpr int NEAR_SCALE = 6;
    static constexpr int NEAR_SPEED = 32;
    static constexpr int NEAR_X[NEAR_COUNT] = {220, 760};
    static constexpr int NEAR_Y[NEAR_COUNT] = {184, 208};

    static constexpr int RAINBOW[RAINBOW_BANDS] = {
        Theme::RAINBOW0, Theme::RAINBOW1, Theme::RAINBOW2,
        Theme::RAINBOW3, Theme::RAINBOW4, Theme::RAINBOW5,
        Theme::RAINBOW6
    };

    static constexpr int SKYLINE_FAR_COUNT = 19;
    static constexpr int SKYLINE_FAR_WIDTHS[SKYLINE_FAR_COUNT] = {
        72, 56, 88, 64, 96, 48, 80, 64, 72, 56,
        88, 48, 80, 64, 72, 56, 88, 64, 48
    };
    static constexpr int SKYLINE_FAR_HEIGHTS[SKYLINE_FAR_COUNT] = {
        84, 60, 108, 72, 120, 64, 96, 76, 88, 60,
        112, 68, 100, 80, 92, 64, 116, 72, 84
    };

    static constexpr int SKYLINE_NEAR_COUNT = 18;
    static constexpr int SKYLINE_NEAR_WIDTHS[SKYLINE_NEAR_COUNT] = {
        96, 64, 80, 48, 88, 72, 96, 56, 80, 64,
        88, 48, 96, 72, 80, 56, 88, 64
    };
    static constexpr int SKYLINE_NEAR_HEIGHTS[SKYLINE_NEAR_COUNT] = {
        120, 96, 150, 84, 170, 108, 136, 90, 160, 100,
        144, 80, 168, 116, 152, 88, 140, 104
    };

    static constexpr int WINDOW_SIZE = 8;
    static constexpr int WINDOW_STEP_X = 16;
    static constexpr int WINDOW_STEP_Y = 20;
    static constexpr int WINDOW_MARGIN_X = 8;
    static constexpr int WINDOW_MARGIN_Y = 12;
    static constexpr int WINDOW_LIT_PERCENT = 40;
    static constexpr int WINDOW_ALPHA[4] = {255, 100, 255, 160};
    static constexpr int WINDOW_COLORS[3] = {
        Theme::ACCENT_GOLD, Theme::VERTEX_FRONTIER, Theme::ACCENT_MAGENTA
    };

    static constexpr int POWER_COUNT = 8;
    static constexpr int POWER_SIZE = 16;
    static constexpr int POWER_X[POWER_COUNT] = {
        120, 260, 400, 540, 680, 820, 1000, 1160
    };
    static constexpr int POWER_Y[POWER_COUNT] = {
        360, 420, 300, 390, 440, 340, 400, 320
    };

    static constexpr int FLOOR_TOTAL = 72;
    static constexpr int FLOOR_BACK_BLOCK = 16;
    static constexpr int FLOOR_MID_BLOCK = 24;
    static constexpr int FLOOR_FRONT_BLOCK = 32;

    static constexpr int ACTION_SCALE = 4;
    static constexpr int ACTION_SPEED = 96;
    static constexpr int ACTION_MARGIN = 200;
    static constexpr int ACTION_Y_OFFSET = 56;
    static constexpr int ACTION_CENTRE = 24;
    static constexpr int GHOST_COUNT = 3;
    static constexpr int GHOST_STATES[GHOST_COUNT] = {2, 4, 5};
    static constexpr int GHOST_OFFSETS[GHOST_COUNT] = {70, 140, 210};

    static constexpr int DOT_SIZE = 8;
    static constexpr int DOT_SPACING = 40;
    static constexpr int DOT_START = 16;

    static constexpr int WINDOWS_PER_BUILDING = 48;
};

struct Shades {

    sf::Color base;
    sf::Color light;
    sf::Color dark;
};

static Shades makeShades(sf::Color base) {
    Shades shades;
    shades.base = base;
    shades.light = PixelSprite::lighten(base);
    shades.dark = PixelSprite::darken(base);
    return shades;
}

static void putVertex(sf::Vertex*& out, float x, float y, sf::Color color) {
    out->position = sf::Vector2f(x, y);
    out->color = color;
    out->texCoords = sf::Vector2f(0.0f, 0.0f);
    ++out;
}

static void putQuad(sf::Vertex*& out, int left, int top, int right, int bottom,
                    sf::Color color) {
    const float l = static_cast<float>(left);
    const float t = static_cast<float>(top);
    const float r = static_cast<float>(right);
    const float b = static_cast<float>(bottom);
    putVertex(out, l, t, color);
    putVertex(out, r, t, color);
    putVertex(out, l, b, color);
    putVertex(out, r, t, color);
    putVertex(out, r, b, color);
    putVertex(out, l, b, color);
}

static void putCell(sf::Vertex*& out, int left, int top, int scale,
                    const Shades& shades) {
    const int right = left + scale;
    const int bottom = top + scale;
    const int bevel = Theme::BEVEL;
    putQuad(out, left, top, right, top + bevel, shades.light);
    putQuad(out, left, top, left + bevel, bottom, shades.light);
    putQuad(out, left, top, right, bottom, shades.base);
    putQuad(out, left, bottom - bevel, right, bottom, shades.dark);
    putQuad(out, right - bevel, top, right, bottom, shades.dark);
}

static void putSprite(sf::Vertex*& out, const char* const* rows, int gridSize,
                      int x, int y, int scale, const Shades& body,
                      const Shades& white, const Shades& black) {
    for (int row = 0; row < gridSize; ++row) {
        for (int col = 0; col < gridSize; ++col) {
            const char key = rows[row][col];
            if (key == 'B') {
                putCell(out, x + col * scale, y + row * scale, scale, body);
            } else if (key == 'W') {
                putCell(out, x + col * scale, y + row * scale, scale, white);
            } else if (key == 'K') {
                putCell(out, x + col * scale, y + row * scale, scale, black);
            }
        }
    }
}

static sf::Color withAlpha(int rgb, int alpha) {
    const sf::Color base = Theme::color(rgb);
    return sf::Color(base.r, base.g, base.b,
                     static_cast<std::uint8_t>(alpha));
}

static unsigned int hashBits(unsigned int value) {
    value ^= value >> 16;
    value *= 2146121005u;
    value ^= value >> 15;
    value *= 2221713035u;
    value ^= value >> 16;
    return value;
}

static int hashValue(int a, int b) {
    const unsigned int mixed =
        hashBits(static_cast<unsigned int>(a) * 73856093u ^
                 static_cast<unsigned int>(b) * 19349663u);
    return static_cast<int>(mixed & 2147483647u);
}

static int triangleBob(float timeSeconds, int phaseOffset) {
    int phase = static_cast<int>(timeSeconds * 2.0f) + phaseOffset;
    phase %= 8;
    if (phase < 0) {
        phase += 8;
    }
    if (phase < 4) {
        return -4 + phase * 2;
    }
    return 4 - (phase - 4) * 2;
}

static int powerBob(float timeSeconds, int index) {
    int phase = static_cast<int>(timeSeconds / 0.3f) + index * 3;
    phase %= 8;
    if (phase < 0) {
        phase += 8;
    }
    if (phase < 4) {
        return -8 + phase * 4;
    }
    return 8 - (phase - 4) * 4;
}

static int rainbowShift(float timeSeconds, int width) {
    if (width <= 0) {
        return 0;
    }
    const int steps = static_cast<int>(timeSeconds / 2.0f);
    int shift = (steps * BackgroundArt::RAINBOW_STEP) % width;
    if (shift < 0) {
        shift += width;
    }
    return shift;
}

static int rainbowY(int x, int width, int shift) {
    if (width <= 0) {
        return BackgroundArt::RAINBOW_BASE_Y;
    }
    int sample = (x + shift) % width;
    if (sample < 0) {
        sample += width;
    }
    const int dx = sample * 2 - width;
    return BackgroundArt::RAINBOW_BASE_Y +
           (BackgroundArt::RAINBOW_AMPLITUDE * dx * dx) / (width * width);
}

static sf::Color skyBandColor(int band) {
    const int percent = (band * 100) / (BackgroundArt::SKY_BANDS - 1);
    if (percent <= BackgroundArt::SKY_MID_PERCENT) {
        return PixelSprite::mix(
            Theme::color(Theme::SKY_TOP), Theme::color(Theme::SKY_MID),
            percent * 100 / BackgroundArt::SKY_MID_PERCENT);
    }
    return PixelSprite::mix(
        Theme::color(Theme::SKY_MID), Theme::color(Theme::SKY_HORIZON),
        (percent - BackgroundArt::SKY_MID_PERCENT) * 100 /
            (100 - BackgroundArt::SKY_MID_PERCENT));
}

static void appendSky(sf::Vertex*& out, int width, int height) {
    const int horizon = height - BackgroundArt::FLOOR_TOTAL;
    if (horizon <= 0) {
        return;
    }
    int edges[BackgroundArt::SKY_BANDS + 1];
    for (int i = 0; i <= BackgroundArt::SKY_BANDS; ++i) {
        edges[i] = (horizon * i / BackgroundArt::SKY_BANDS) & ~7;
    }
    edges[BackgroundArt::SKY_BANDS] = horizon;
    for (int i = 0; i < BackgroundArt::SKY_BANDS; ++i) {
        putQuad(out, 0, edges[i], width, edges[i + 1], skyBandColor(i));
    }
}

static void appendStars(sf::Vertex*& out, float timeSeconds, int width,
                        int height) {
    const int top = height * 55 / 100;
    if (width <= 16 || top <= 16) {
        return;
    }
    const int spanX = width - 16;
    const int spanY = top - 16;
    const int colors[3] = {Theme::TEXT, Theme::ACCENT_GOLD,
                           Theme::VERTEX_FRONTIER};
    for (int i = 0; i < BackgroundArt::STAR_COUNT; ++i) {
        const int x = 8 + hashValue(i, 17) % spanX;
        const int y = 8 + hashValue(i, 29) % spanY;
        int phase = (static_cast<int>(timeSeconds / 0.4f) + i) % 4;
        if (phase < 0) {
            phase += 4;
        }
        putQuad(out, x, y, x + BackgroundArt::STAR_SIZE,
                y + BackgroundArt::STAR_SIZE,
                withAlpha(colors[i % 3], BackgroundArt::STAR_ALPHA[phase]));
    }
}

static void appendSquareRing(sf::Vertex*& out, int cx, int cy, int outer,
                             int thickness, int color, int alpha) {
    const int left = cx - outer;
    const int right = cx + outer;
    const int top = cy - outer;
    const int bottom = cy + outer;
    const int step = BackgroundArt::GLOW_STEP;
    const sf::Color shade = withAlpha(color, alpha);
    putQuad(out, left + step, top, right - step, top + thickness, shade);
    putQuad(out, left + step, bottom - thickness, right - step, bottom, shade);
    putQuad(out, left, top + step, left + thickness, bottom - step, shade);
    putQuad(out, right - thickness, top + step, right, bottom - step, shade);
}

static void appendSun(sf::Vertex*& out, float timeSeconds) {
    const int pulseStep = static_cast<int>(timeSeconds / 1.5f);
    const int pulse = pulseStep % 2 == 0 ? 0 : BackgroundArt::GLOW_STEP;
    const int half = BackgroundArt::SUN_GRID * BackgroundArt::SUN_SCALE / 2;
    const int cx = BackgroundArt::SUN_X + half;
    const int cy = BackgroundArt::SUN_Y + half;
    for (int ring = BackgroundArt::GLOW_RINGS - 1; ring >= 0; --ring) {
        const int outer = BackgroundArt::GLOW_BASE +
                          ring * BackgroundArt::GLOW_GAP + pulse;
        int alpha = Theme::SUN_GLOW_ALPHA2;
        if (ring == 0) {
            alpha = Theme::SUN_GLOW_ALPHA0;
        } else if (ring == 1) {
            alpha = Theme::SUN_GLOW_ALPHA1;
        }
        appendSquareRing(out, cx, cy, outer,
                         BackgroundArt::GLOW_THICKNESS,
                         Theme::ACCENT_ORANGE, alpha);
    }
    const Shades gold = makeShades(Theme::color(Theme::ACCENT_GOLD));
    const Shades white = makeShades(Theme::color(Theme::TEXT));
    const Shades black = makeShades(Theme::color(Theme::BACKGROUND));
    putSprite(out, BackgroundArt::SUN, BackgroundArt::SUN_GRID,
              BackgroundArt::SUN_X, BackgroundArt::SUN_Y,
              BackgroundArt::SUN_SCALE, gold, white, black);
}

static void appendRainbow(sf::Vertex*& out, float timeSeconds, int width,
                          int height) {
    const int limit = height * 45 / 100;
    const int shift = rainbowShift(timeSeconds, width);
    for (int band = 0; band < BackgroundArt::RAINBOW_BANDS; ++band) {
        const sf::Color color = withAlpha(BackgroundArt::RAINBOW[band],
                                          Theme::RAINBOW_ALPHA);
        const sf::Color edge = PixelSprite::mix(
            color, Theme::color(Theme::WHITE), 30);
        for (int x = 0; x < width; x += BackgroundArt::RAINBOW_STEP) {
            const int y = rainbowY(x, width, shift) +
                          band * BackgroundArt::RAINBOW_BAND_HEIGHT;
            if (y + BackgroundArt::RAINBOW_BAND_HEIGHT > limit) {
                continue;
            }
            putQuad(out, x, y, x + BackgroundArt::RAINBOW_STEP,
                    y + BackgroundArt::RAINBOW_BAND_HEIGHT, color);
            putQuad(out, x, y, x + BackgroundArt::RAINBOW_STEP,
                    y + BackgroundArt::RAINBOW_EDGE_HEIGHT, edge);
        }
    }
}

static void appendSparkles(sf::Vertex*& out, float timeSeconds, int width,
                           int height) {
    const int top = height * 45 / 100;
    if (width <= 32 || top <= 40) {
        return;
    }
    const int spanX = width - 32;
    const int spanY = top - 40;
    for (int i = 0; i < BackgroundArt::SPARKLE_COUNT; ++i) {
        const int x = 16 + hashValue(i, 71) % spanX;
        const int y = 40 + hashValue(i, 83) % spanY;
        int phase = (static_cast<int>(timeSeconds / 0.3f) +
                     hashValue(i, 97)) % 4;
        if (phase < 0) {
            phase += 4;
        }
        const sf::Color color = withAlpha(
            BackgroundArt::RAINBOW[i % BackgroundArt::RAINBOW_BANDS],
            BackgroundArt::SPARKLE_ALPHA[phase]);
        putQuad(out, x - BackgroundArt::SPARKLE_ARM, y,
                x + BackgroundArt::SPARKLE_ARM + BackgroundArt::SPARKLE_THICK,
                y + BackgroundArt::SPARKLE_THICK, color);
        putQuad(out, x, y - BackgroundArt::SPARKLE_ARM,
                x + BackgroundArt::SPARKLE_THICK,
                y + BackgroundArt::SPARKLE_ARM + BackgroundArt::SPARKLE_THICK,
                color);
    }
}

static void putCloud(sf::Vertex*& out, const char* const* rows, int scale,
                     int x, int y, const Shades& body, const Shades& shadow) {
    for (int row = 0; row < BackgroundArt::CLOUD_HEIGHT; ++row) {
        for (int col = 0; col < BackgroundArt::CLOUD_WIDTH; ++col) {
            if (rows[row][col] == 'B') {
                const int left = x + col * scale + 4;
                const int top = y + row * scale + 4;
                putQuad(out, left, top, left + scale, top + scale,
                        shadow.base);
            }
        }
    }
    for (int row = 0; row < BackgroundArt::CLOUD_HEIGHT; ++row) {
        for (int col = 0; col < BackgroundArt::CLOUD_WIDTH; ++col) {
            if (rows[row][col] == 'B') {
                putCell(out, x + col * scale, y + row * scale, scale, body);
            }
        }
    }
}

static void appendCloudLayer(sf::Vertex*& out, float timeSeconds, int width,
                             int scale, int speed, const int* starts,
                             const int* ys, int count, const char* const* rows,
                             int bobPhase, const Shades& body,
                             const Shades& shadow) {
    const int cloudWidth = BackgroundArt::CLOUD_WIDTH * scale;
    const int span = width + cloudWidth;
    if (span <= 0) {
        return;
    }
    const int bob = triangleBob(timeSeconds, bobPhase);
    for (int i = 0; i < count; ++i) {
        const float raw = std::fmod(static_cast<float>(starts[i]) +
                                    static_cast<float>(speed) * timeSeconds,
                                    static_cast<float>(span));
        const int x = static_cast<int>(std::lround(raw)) - cloudWidth;
        putCloud(out, rows, scale, x, ys[i] + bob, body, shadow);
    }
}

static const char* const* cloudRows(int index) {
    if (index == 1) {
        return BackgroundArt::CLOUD_B;
    }
    if (index == 2) {
        return BackgroundArt::CLOUD_C;
    }
    return BackgroundArt::CLOUD_A;
}

static void appendClouds(sf::Vertex*& out, float timeSeconds, int width) {
    const Shades body = makeShades(Theme::color(Theme::TEXT));
    const Shades shadow = makeShades(Theme::color(Theme::CLOUD_SHADOW));
    appendCloudLayer(out, timeSeconds, width, BackgroundArt::FAR_SCALE,
                     BackgroundArt::FAR_SPEED, BackgroundArt::FAR_X,
                     BackgroundArt::FAR_Y, BackgroundArt::FAR_COUNT,
                     cloudRows(0), 0, body, shadow);
    appendCloudLayer(out, timeSeconds, width, BackgroundArt::MID_SCALE,
                     BackgroundArt::MID_SPEED, BackgroundArt::MID_X,
                     BackgroundArt::MID_Y, BackgroundArt::MID_COUNT,
                     cloudRows(1), 2, body, shadow);
    appendCloudLayer(out, timeSeconds, width, BackgroundArt::NEAR_SCALE,
                     BackgroundArt::NEAR_SPEED, BackgroundArt::NEAR_X,
                     BackgroundArt::NEAR_Y, BackgroundArt::NEAR_COUNT,
                     cloudRows(2), 4, body, shadow);
}

static void appendSkylineLayer(sf::Vertex*& out, float timeSeconds, int width,
                               int horizon, int color, int layer,
                               const int* widths, const int* heights,
                               int count) {
    const sf::Color buildingColor = Theme::color(color);
    int x = 0;
    for (int i = 0; i < count && x < width; ++i) {
        int w = widths[i];
        if (x + w > width) {
            w = width - x;
        }
        const int top = horizon - heights[i];
        putQuad(out, x, top, x + w, horizon, buildingColor);
        int windowIndex = 0;
        for (int wy = top + BackgroundArt::WINDOW_MARGIN_Y;
             wy + BackgroundArt::WINDOW_SIZE <=
                 horizon - BackgroundArt::WINDOW_MARGIN_Y;
             wy += BackgroundArt::WINDOW_STEP_Y) {
            for (int wx = x + BackgroundArt::WINDOW_MARGIN_X;
                 wx + BackgroundArt::WINDOW_SIZE <=
                     x + w - BackgroundArt::WINDOW_MARGIN_X;
                 wx += BackgroundArt::WINDOW_STEP_X) {
                const int hval = hashValue(
                    layer * 1000 + i * 64 + windowIndex, 131);
                ++windowIndex;
                if (hval % 100 >= BackgroundArt::WINDOW_LIT_PERCENT) {
                    continue;
                }
                int phase = (static_cast<int>(timeSeconds / 1.2f) +
                             (hval >> 8)) % 4;
                if (phase < 0) {
                    phase += 4;
                }
                putQuad(out, wx, wy,
                        wx + BackgroundArt::WINDOW_SIZE,
                        wy + BackgroundArt::WINDOW_SIZE,
                        withAlpha(
                            BackgroundArt::WINDOW_COLORS[hval % 3],
                            BackgroundArt::WINDOW_ALPHA[phase]));
            }
        }
        x += widths[i];
    }
}

static void appendBevelledSquare(sf::Vertex*& out, int x, int y, int size,
                                 int color) {
    const Shades shades = makeShades(Theme::color(color));
    const int bevel = 2;
    putQuad(out, x, y, x + size, y + size, shades.base);
    putQuad(out, x, y, x + size, y + bevel, shades.light);
    putQuad(out, x, y, x + bevel, y + size, shades.light);
    putQuad(out, x, y + size - bevel, x + size, y + size, shades.dark);
    putQuad(out, x + size - bevel, y, x + size, y + size, shades.dark);
}

static void appendPowerPellets(sf::Vertex*& out, float timeSeconds) {
    for (int i = 0; i < BackgroundArt::POWER_COUNT; ++i) {
        const int x = BackgroundArt::POWER_X[i] -
                      BackgroundArt::POWER_SIZE / 2;
        const int y = BackgroundArt::POWER_Y[i] + powerBob(timeSeconds, i) -
                      BackgroundArt::POWER_SIZE / 2;
        appendBevelledSquare(out, x, y, BackgroundArt::POWER_SIZE,
                             Theme::ACCENT_GOLD);
    }
}

static void appendFloorRow(sf::Vertex*& out, int width, int top, int block,
                           int height, int color) {
    const Shades shades = makeShades(Theme::color(color));
    const int bevel = 2;
    for (int x = 0; x < width; x += block) {
        int w = block;
        if (x + w > width) {
            w = width - x;
        }
        putQuad(out, x, top, x + w, top + height, shades.base);
        putQuad(out, x, top, x + w, top + bevel, shades.light);
        putQuad(out, x, top, x + bevel, top + height, shades.light);
        putQuad(out, x, top + height - bevel, x + w, top + height,
                shades.dark);
        putQuad(out, x + w - bevel, top, x + w, top + height, shades.dark);
    }
}

static int chomperX(float timeSeconds, int width) {
    const int span = width + BackgroundArt::ACTION_MARGIN * 2;
    if (span <= 0) {
        return 0;
    }
    float raw = std::fmod(static_cast<float>(BackgroundArt::ACTION_SPEED) *
                          timeSeconds, static_cast<float>(span));
    if (raw < 0.0f) {
        raw += static_cast<float>(span);
    }
    return static_cast<int>(std::lround(raw)) - BackgroundArt::ACTION_MARGIN;
}

static void appendFloor(sf::Vertex*& out, int width, int height) {
    const int backTop = height - BackgroundArt::FLOOR_TOTAL;
    const int midTop = height - BackgroundArt::FLOOR_FRONT_BLOCK -
                       BackgroundArt::FLOOR_MID_BLOCK;
    const int frontTop = height - BackgroundArt::FLOOR_FRONT_BLOCK;

    appendFloorRow(out, width, backTop, BackgroundArt::FLOOR_BACK_BLOCK,
                   BackgroundArt::FLOOR_BACK_BLOCK, Theme::FLOOR_BACK);
    appendFloorRow(out, width, midTop, BackgroundArt::FLOOR_MID_BLOCK,
                   BackgroundArt::FLOOR_MID_BLOCK, Theme::FLOOR_MID);
    appendFloorRow(out, width, frontTop, BackgroundArt::FLOOR_FRONT_BLOCK,
                   BackgroundArt::FLOOR_FRONT_BLOCK, Theme::FLOOR_FRONT);

    putQuad(out, 0, frontTop, width, frontTop + 2,
            Theme::color(Theme::MAZE_OUTLINE));
}

static void appendDots(sf::Vertex*& out, float timeSeconds, int width,
                       int height) {
    const int chomper = chomperX(timeSeconds, width);
    const int chomperCentre = chomper + BackgroundArt::ACTION_CENTRE;
    const int centreY = height - BackgroundArt::ACTION_Y_OFFSET +
                        BackgroundArt::ACTION_CENTRE;
    const int half = BackgroundArt::DOT_SIZE / 2;
    for (int x = BackgroundArt::DOT_START; x < width;
         x += BackgroundArt::DOT_SPACING) {
        if (x <= chomperCentre) {
            continue;
        }
        putQuad(out, x - half, centreY - half, x + half, centreY + half,
                Theme::color(Theme::ACCENT_GOLD));
    }
}

static void appendAction(sf::Vertex*& out, float timeSeconds, int width,
                         int height) {
    const int chomper = chomperX(timeSeconds, width);
    const int y = height - BackgroundArt::ACTION_Y_OFFSET;
    const Shades white = makeShades(Theme::color(Theme::TEXT));
    const Shades black = makeShades(Theme::color(Theme::BACKGROUND));

    for (int i = 0; i < BackgroundArt::GHOST_COUNT; ++i) {
        const int state = BackgroundArt::GHOST_STATES[i];
        const Shades body = makeShades(Theme::stateColor(state));
        putSprite(out, SpriteArt::spookRows(state), Theme::SPRITE_GRID,
                  chomper - BackgroundArt::GHOST_OFFSETS[i], y,
                  BackgroundArt::ACTION_SCALE, body, white, black);
    }

    const int frames[6] = {0, 1, 2, 3, 2, 1};
    int phase = static_cast<int>(timeSeconds * 8.0f) % 6;
    if (phase < 0) {
        phase += 6;
    }
    ChomperBuf buf;
    const char* const* rows = SpriteArt::chomperRows(
        frames[phase], SpriteArt::RIGHT, buf);
    const Shades body = makeShades(Theme::stateColor(Theme::CURRENT));
    putSprite(out, rows, Theme::SPRITE_GRID, chomper, y,
              BackgroundArt::ACTION_SCALE, body, white, black);
}

static void appendDim(sf::Vertex*& out, int width, int height, int dim) {
    const int alpha = dim != 0 ? Theme::DIM_ALPHA : 0;
    putQuad(out, 0, 0, width, height, withAlpha(Theme::BACKGROUND, alpha));
}

static int backQuadCapacity(int width) {
    const int rainbowColumns = width / BackgroundArt::RAINBOW_STEP + 2;
    const int floorBlocks = width / BackgroundArt::FLOOR_BACK_BLOCK +
                            width / BackgroundArt::FLOOR_MID_BLOCK +
                            width / BackgroundArt::FLOOR_FRONT_BLOCK + 3;
    const int dots = width / BackgroundArt::DOT_SPACING + 2;
    const int clouds = (BackgroundArt::FAR_COUNT + BackgroundArt::MID_COUNT +
                        BackgroundArt::NEAR_COUNT) *
                       BackgroundArt::CLOUD_HEIGHT *
                       BackgroundArt::CLOUD_WIDTH;
    int quads = BackgroundArt::SKY_BANDS;
    quads += BackgroundArt::STAR_COUNT;
    quads += BackgroundArt::SUN_GRID * BackgroundArt::SUN_GRID * 5;
    quads += BackgroundArt::GLOW_RINGS * 4;
    quads += BackgroundArt::RAINBOW_BANDS * rainbowColumns * 2;
    quads += BackgroundArt::SPARKLE_COUNT * 2;
    quads += clouds * 6;
    quads += BackgroundArt::SKYLINE_FAR_COUNT +
             BackgroundArt::SKYLINE_NEAR_COUNT;
    quads += (BackgroundArt::SKYLINE_FAR_COUNT +
              BackgroundArt::SKYLINE_NEAR_COUNT) *
             BackgroundArt::WINDOWS_PER_BUILDING;
    quads += BackgroundArt::POWER_COUNT * 5;
    quads += floorBlocks * 5;
    quads += dots;
    return quads * 6 + 64;
}

static int frontQuadCapacity() {
    const int sprites = BackgroundArt::GHOST_COUNT + 1;
    return (sprites * Theme::SPRITE_GRID * Theme::SPRITE_GRID * 5 + 1) * 6 +
           64;
}

void BackgroundScene::draw(sf::RenderTarget& target, float timeSeconds,
                           int width, int height, int dim) {
    sf::VertexArray back(sf::PrimitiveType::Triangles,
                         static_cast<std::size_t>(backQuadCapacity(width)));
    sf::Vertex* out = &back[0];
    appendSky(out, width, height);
    appendStars(out, timeSeconds, width, height);
    appendSun(out, timeSeconds);
    appendRainbow(out, timeSeconds, width, height);
    appendSparkles(out, timeSeconds, width, height);
    appendClouds(out, timeSeconds, width);

    const int horizon = height - BackgroundArt::FLOOR_TOTAL;
    appendSkylineLayer(out, timeSeconds, width, horizon, Theme::SKYLINE_FAR,
                       0, BackgroundArt::SKYLINE_FAR_WIDTHS,
                       BackgroundArt::SKYLINE_FAR_HEIGHTS,
                       BackgroundArt::SKYLINE_FAR_COUNT);
    appendSkylineLayer(out, timeSeconds, width, horizon, Theme::SKYLINE_NEAR,
                       1, BackgroundArt::SKYLINE_NEAR_WIDTHS,
                       BackgroundArt::SKYLINE_NEAR_HEIGHTS,
                       BackgroundArt::SKYLINE_NEAR_COUNT);
    appendPowerPellets(out, timeSeconds);
    appendFloor(out, width, height);
    appendDots(out, timeSeconds, width, height);
    back.resize(static_cast<std::size_t>(out - &back[0]));

    sf::VertexArray front(sf::PrimitiveType::Triangles,
                          static_cast<std::size_t>(frontQuadCapacity()));
    sf::Vertex* actorOut = &front[0];
    appendAction(actorOut, timeSeconds, width, height);
    appendDim(actorOut, width, height, dim);
    front.resize(static_cast<std::size_t>(actorOut - &front[0]));

    target.draw(back);
    target.draw(front);
}
