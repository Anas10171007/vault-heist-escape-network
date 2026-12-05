#include "gui/core/BackgroundScene.h"

#include "gui/core/PixelSprite.h"
#include "gui/core/SpriteArt.h"
#include "gui/core/Theme.h"

#include <SFML/Graphics/VertexArray.hpp>

#include <cmath>
#include <cstdint>

struct BackgroundArt
{
    static constexpr int SKY_BANDS = 12;
    static constexpr int RAINBOW_BANDS = 7;
    static constexpr int RAINBOW_BAND_HEIGHT = 24;
    static constexpr int RAINBOW_STEP = 8;
    static constexpr int RAINBOW_BASE_Y = 40;
    static constexpr int RAINBOW_AMPLITUDE = 100;
    static constexpr int CLOUD_WIDTH = 12;
    static constexpr int CLOUD_HEIGHT = 6;
    static constexpr int CLOUD_HALF = 6;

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

    static constexpr int FLOOR_TOTAL = 72;
    static constexpr int FLOOR_BACK_BLOCK = 16;
    static constexpr int FLOOR_MID_BLOCK = 24;
    static constexpr int FLOOR_FRONT_BLOCK = 32;

    static constexpr int ACTION_SCALE = 4;
    static constexpr int ACTION_SPEED = 96;
    static constexpr int ACTION_MARGIN = 200;
    static constexpr int ACTION_Y_OFFSET = 56;
    static constexpr int GHOST_COUNT = 3;
    static constexpr int GHOST_STATES[GHOST_COUNT] = {2, 4, 5};
    static constexpr int GHOST_OFFSETS[GHOST_COUNT] = {70, 140, 210};
};

static sf::Color withAlpha(int rgb, int alpha) {
    const sf::Color base = Theme::color(rgb);
    return sf::Color(base.r, base.g, base.b,
                     static_cast<std::uint8_t>(alpha));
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

static void appendSky(sf::VertexArray& va, int width, int height) {
    int edges[BackgroundArt::SKY_BANDS + 1];
    for (int i = 0; i <= BackgroundArt::SKY_BANDS; ++i) {
        edges[i] = (height * i / BackgroundArt::SKY_BANDS) & ~7;
    }
    edges[BackgroundArt::SKY_BANDS] = height;
    for (int i = 0; i < BackgroundArt::SKY_BANDS; ++i) {
        const int percent = (i * 100) / (BackgroundArt::SKY_BANDS - 1);
        const sf::Color color = PixelSprite::mix(
            Theme::color(Theme::SKY_TOP), Theme::color(Theme::SKY_BOTTOM),
            percent);
        PixelSprite::quad(va, 0.0f, static_cast<float>(edges[i]),
                          static_cast<float>(width),
                          static_cast<float>(edges[i + 1]), color);
    }
}

static void appendRainbow(sf::VertexArray& va, float timeSeconds,
                          int width, int height) {
    const int limit = height * 45 / 100;
    const int shift = rainbowShift(timeSeconds, width);
    for (int band = 0; band < BackgroundArt::RAINBOW_BANDS; ++band) {
        const sf::Color color = withAlpha(BackgroundArt::RAINBOW[band],
                                          Theme::RAINBOW_ALPHA);
        for (int x = 0; x < width; x += BackgroundArt::RAINBOW_STEP) {
            const int y = rainbowY(x, width, shift) +
                          band * BackgroundArt::RAINBOW_BAND_HEIGHT;
            if (y + BackgroundArt::RAINBOW_BAND_HEIGHT > limit) {
                continue;
            }
            PixelSprite::quad(va, static_cast<float>(x), static_cast<float>(y),
                              static_cast<float>(x + BackgroundArt::RAINBOW_STEP),
                              static_cast<float>(y +
                                  BackgroundArt::RAINBOW_BAND_HEIGHT),
                              color);
        }
    }
}

static void appendCloudHalf(sf::VertexArray& va, const char* const* rows,
                            int columnOffset, int scale, int x, int y,
                            const SpritePalette& palette) {
    const char* shifted[BackgroundArt::CLOUD_HEIGHT];
    for (int r = 0; r < BackgroundArt::CLOUD_HEIGHT; ++r) {
        shifted[r] = rows[r] + columnOffset;
    }
    PixelSprite::append(va, shifted, BackgroundArt::CLOUD_HALF, palette,
                        static_cast<float>(x + columnOffset * scale),
                        static_cast<float>(y), scale);
}

static void appendCloud(sf::VertexArray& va, const char* const* rows,
                        int scale, int x, int y) {
    SpritePalette shadow;
    shadow.set('B', Theme::color(Theme::CLOUD_SHADOW));
    appendCloudHalf(va, rows, 0, scale, x + 4, y + 4, shadow);
    appendCloudHalf(va, rows, BackgroundArt::CLOUD_HALF, scale, x + 4, y + 4,
                    shadow);

    SpritePalette body;
    body.set('B', Theme::color(Theme::TEXT));
    appendCloudHalf(va, rows, 0, scale, x, y, body);
    appendCloudHalf(va, rows, BackgroundArt::CLOUD_HALF, scale, x, y, body);
}

static void appendCloudLayer(sf::VertexArray& va, float timeSeconds, int width,
                             int scale, int speed, const int* starts,
                             const int* ys, int count, const char* const* rows,
                             int bobPhase) {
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
        appendCloud(va, rows, scale, x, ys[i] + bob);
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

static void appendClouds(sf::VertexArray& va, float timeSeconds, int width) {
    appendCloudLayer(va, timeSeconds, width, BackgroundArt::FAR_SCALE,
                     BackgroundArt::FAR_SPEED, BackgroundArt::FAR_X,
                     BackgroundArt::FAR_Y, BackgroundArt::FAR_COUNT,
                     cloudRows(0), 0);
    appendCloudLayer(va, timeSeconds, width, BackgroundArt::MID_SCALE,
                     BackgroundArt::MID_SPEED, BackgroundArt::MID_X,
                     BackgroundArt::MID_Y, BackgroundArt::MID_COUNT,
                     cloudRows(1), 2);
    appendCloudLayer(va, timeSeconds, width, BackgroundArt::NEAR_SCALE,
                     BackgroundArt::NEAR_SPEED, BackgroundArt::NEAR_X,
                     BackgroundArt::NEAR_Y, BackgroundArt::NEAR_COUNT,
                     cloudRows(2), 4);
}

static void appendFloorRow(sf::VertexArray& va, int width, int top, int block,
                           int height, int color) {
    const sf::Color base = Theme::color(color);
    const sf::Color light = PixelSprite::lighten(base);
    const sf::Color dark = PixelSprite::darken(base);
    const int bevel = 2;
    for (int x = 0; x < width; x += block) {
        int w = block;
        if (x + w > width) {
            w = width - x;
        }
        PixelSprite::quad(va, static_cast<float>(x), static_cast<float>(top),
                          static_cast<float>(x + w),
                          static_cast<float>(top + height), base);
        PixelSprite::quad(va, static_cast<float>(x), static_cast<float>(top),
                          static_cast<float>(x + w),
                          static_cast<float>(top + bevel), light);
        PixelSprite::quad(va, static_cast<float>(x), static_cast<float>(top),
                          static_cast<float>(x + bevel),
                          static_cast<float>(top + height), light);
        PixelSprite::quad(va, static_cast<float>(x),
                          static_cast<float>(top + height - bevel),
                          static_cast<float>(x + w),
                          static_cast<float>(top + height), dark);
        PixelSprite::quad(va, static_cast<float>(x + w - bevel),
                          static_cast<float>(top),
                          static_cast<float>(x + w),
                          static_cast<float>(top + height), dark);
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

static void appendFloor(sf::VertexArray& va, float timeSeconds,
                        int width, int height) {
    const int backTop = height - BackgroundArt::FLOOR_TOTAL;
    const int midTop = height - BackgroundArt::FLOOR_FRONT_BLOCK -
                       BackgroundArt::FLOOR_MID_BLOCK;
    const int frontTop = height - BackgroundArt::FLOOR_FRONT_BLOCK;

    appendFloorRow(va, width, backTop, BackgroundArt::FLOOR_BACK_BLOCK,
                   BackgroundArt::FLOOR_BACK_BLOCK, Theme::FLOOR_BACK);
    appendFloorRow(va, width, midTop, BackgroundArt::FLOOR_MID_BLOCK,
                   BackgroundArt::FLOOR_MID_BLOCK, Theme::FLOOR_MID);
    appendFloorRow(va, width, frontTop, BackgroundArt::FLOOR_FRONT_BLOCK,
                   BackgroundArt::FLOOR_FRONT_BLOCK, Theme::FLOOR_FRONT);

    PixelSprite::quad(va, 0.0f, static_cast<float>(frontTop),
                      static_cast<float>(width),
                      static_cast<float>(frontTop + 2),
                      Theme::color(Theme::MAZE_OUTLINE));

    const int chomper = chomperX(timeSeconds, width);
    for (int x = 16; x < width; x += 32) {
        if (x < chomper) {
            continue;
        }
        PixelSprite::quad(va, static_cast<float>(x - 2),
                          static_cast<float>(frontTop + 14),
                          static_cast<float>(x + 2),
                          static_cast<float>(frontTop + 18),
                          Theme::color(Theme::EDGE_DOT_UNUSED));
    }
}

static void appendAction(sf::VertexArray& va, float timeSeconds,
                         int width, int height) {
    const int chomper = chomperX(timeSeconds, width);
    const int y = height - BackgroundArt::ACTION_Y_OFFSET;

    for (int i = 0; i < BackgroundArt::GHOST_COUNT; ++i) {
        const int gx = chomper - BackgroundArt::GHOST_OFFSETS[i];
        SpriteArt::appendSpook(va, BackgroundArt::GHOST_STATES[i],
                               Theme::stateColor(BackgroundArt::GHOST_STATES[i]),
                               static_cast<float>(gx), static_cast<float>(y),
                               BackgroundArt::ACTION_SCALE);
    }

    const int frames[6] = {0, 1, 2, 3, 2, 1};
    int phase = static_cast<int>(timeSeconds * 8.0f) % 6;
    if (phase < 0) {
        phase += 6;
    }
    SpriteArt::appendChomper(va, frames[phase], SpriteArt::RIGHT,
                             Theme::stateColor(Theme::CURRENT),
                             static_cast<float>(chomper),
                             static_cast<float>(y),
                             BackgroundArt::ACTION_SCALE);
}

static void appendDim(sf::VertexArray& va, int width, int height, int dim) {
    const int alpha = dim != 0 ? Theme::DIM_ALPHA : 0;
    PixelSprite::quad(va, 0.0f, 0.0f, static_cast<float>(width),
                      static_cast<float>(height),
                      withAlpha(Theme::BACKGROUND, alpha));
}

void BackgroundScene::draw(sf::RenderTarget& target, float timeSeconds,
                           int width, int height, int dim) {
    sf::VertexArray va(sf::PrimitiveType::Triangles);
    appendSky(va, width, height);
    appendRainbow(va, timeSeconds, width, height);
    appendClouds(va, timeSeconds, width);
    appendFloor(va, timeSeconds, width, height);
    appendAction(va, timeSeconds, width, height);
    appendDim(va, width, height, dim);
    target.draw(va);
}
