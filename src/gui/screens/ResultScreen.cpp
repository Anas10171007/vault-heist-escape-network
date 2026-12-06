#include "gui/screens/ResultScreen.h"

#include "gui/core/BackgroundScene.h"
#include "gui/core/PixelSprite.h"
#include "gui/core/Theme.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include <cmath>
#include <cstdint>
#include <string>

struct ButtonAction {
    static constexpr int RETRY = 0;
    static constexpr int NEXT = 1;
    static constexpr int MENU = 2;
};

struct ButtonSlot {
    int x;
    int y;
    int w;
    int h;
    const char* label;
    int action;
};

struct StarArt {
    static constexpr const char* const ROWS[Theme::STAR_GRID7] = {
        "...B...", "...B...", "..BBB..", "BBBBBBB",
        ".BBBBB.", "..B.B..", ".B...B."
    };
};

struct SparkDir {
    static constexpr int DX[Theme::RESULT_SPARKLE_COUNT] = {1, 1, 0, -1, -1, -1, 0, 1};
    static constexpr int DY[Theme::RESULT_SPARKLE_COUNT] = {0, 1, 1, 1, 0, -1, -1, -1};
};

struct RainbowArt {
    static constexpr int COLORS[7] = {
        Theme::RAINBOW0, Theme::RAINBOW1, Theme::RAINBOW2, Theme::RAINBOW3,
        Theme::RAINBOW4, Theme::RAINBOW5, Theme::RAINBOW6
    };
};

static void setButtons(ButtonSlot out[3]) {
    const int w = Theme::FONT_SCREEN_TITLE * 8;
    const int h = Theme::FONT_HEADING * 2;
    const int gap = Theme::FONT_PANEL_BODY;
    const int y = Theme::RESULT_BUTTON_Y;
    const int total = w * 3 + gap * 2;
    int x = (Theme::WINDOW_WIDTH - total) / 2;
    out[0] = {x, y, w, h, "Retry", ButtonAction::RETRY};
    x += w + gap;
    out[1] = {x, y, w, h, "Next level", ButtonAction::NEXT};
    x += w + gap;
    out[2] = {x, y, w, h, "Menu", ButtonAction::MENU};
}

static bool inside(int px, int py, const ButtonSlot& slot) {
    return px >= slot.x && px < slot.x + slot.w &&
           py >= slot.y && py < slot.y + slot.h;
}

static int textWidth(const sf::Font& font, const std::string& text,
                     unsigned int size) {
    sf::Text label(font, text, size);
    return static_cast<int>(std::ceil(label.getLocalBounds().size.x));
}

static sf::Color withAlpha(int rgb, int alpha) {
    const sf::Color base = Theme::color(rgb);
    return sf::Color(base.r, base.g, base.b,
                     static_cast<std::uint8_t>(alpha));
}

static void appendRect(sf::VertexArray& va, int x, int y, int w, int h,
                       sf::Color color) {
    PixelSprite::quad(va, static_cast<float>(x), static_cast<float>(y),
                      static_cast<float>(x + w), static_cast<float>(y + h),
                      color);
}

static void appendFrame(sf::VertexArray& va, int x, int y, int w, int h,
                        int thickness, sf::Color color) {
    PixelSprite::quad(va, static_cast<float>(x), static_cast<float>(y),
                      static_cast<float>(x + w),
                      static_cast<float>(y + thickness), color);
    PixelSprite::quad(va, static_cast<float>(x),
                      static_cast<float>(y + h - thickness),
                      static_cast<float>(x + w), static_cast<float>(y + h),
                      color);
    PixelSprite::quad(va, static_cast<float>(x), static_cast<float>(y),
                      static_cast<float>(x + thickness),
                      static_cast<float>(y + h), color);
    PixelSprite::quad(va, static_cast<float>(x + w - thickness),
                      static_cast<float>(y), static_cast<float>(x + w),
                      static_cast<float>(y + h), color);
}

static void paint(sf::RenderWindow& window, const sf::Font& font,
                  const std::string& text, unsigned int size, int x, int y,
                  int rgb) {
    sf::Text label(font, text, size);
    const sf::FloatRect bounds = label.getLocalBounds();
    const int tx = x - static_cast<int>(std::round(bounds.position.x));
    const int ty = y - static_cast<int>(std::round(bounds.position.y));
    label.setFillColor(Theme::color(rgb));
    label.setPosition(sf::Vector2f(static_cast<float>(tx),
                                   static_cast<float>(ty)));
    window.draw(label);
}

static int writeInt(char* out, int value) {
    char digits[16];
    int count = 0;
    int n = value;
    if (n < 0) {
        n = 0;
    }
    if (n == 0) {
        digits[count++] = '0';
    }
    while (n > 0 && count < 16) {
        digits[count++] = static_cast<char>('0' + (n % 10));
        n /= 10;
    }
    int len = 0;
    for (int i = count - 1; i >= 0; --i) {
        out[len++] = digits[i];
    }
    out[len] = '\0';
    return len;
}

static bool isWordSpace(char ch) {
    return ch == ' ' || ch == '\n';
}

static int wrapText(const sf::Font& font, const std::string& text,
                    unsigned int size, int maxWidth,
                    std::string out[Theme::EXPLANATION_LINES]) {
    int count = 0;
    int pos = 0;
    const int n = static_cast<int>(text.size());
    while (pos < n && count < Theme::EXPLANATION_LINES) {
        while (pos < n &&
               isWordSpace(text[static_cast<std::string::size_type>(pos)])) {
            ++pos;
        }
        if (pos >= n) {
            break;
        }
        std::string line;
        while (pos < n &&
               !isWordSpace(text[static_cast<std::string::size_type>(pos)])) {
            const char ch = text[static_cast<std::string::size_type>(pos)];
            if (line.empty()) {
                line += ch;
                ++pos;
                continue;
            }
            const std::string trial = line + " " + ch;
            if (textWidth(font, trial, size) > maxWidth) {
                break;
            }
            line = trial;
            ++pos;
        }
        out[count] = line;
        ++count;
    }
    return count;
}

static unsigned int hashBits(unsigned int value) {
    value ^= value >> 16;
    value *= 2146121005u;
    value ^= value >> 15;
    value *= 2221713035u;
    value ^= value >> 16;
    return value;
}

static int hashIndex(int index, int salt) {
    const unsigned int mixed =
        hashBits(static_cast<unsigned int>(index) * 73856093u ^
                 static_cast<unsigned int>(salt) * 19349663u);
    return static_cast<int>(mixed & 2147483647u);
}

static int steppedSway(int phase) {
    phase %= 8;
    if (phase < 0) {
        phase += 8;
    }
    const int amplitude = Theme::RESULT_CONFETTI_SWAY;
    if (phase < 4) {
        return -amplitude + phase * (amplitude / 2);
    }
    return amplitude - (phase - 4) * (amplitude / 2);
}

static void drawStar(sf::VertexArray& va, int x, int y, int rgb) {
    SpritePalette palette;
    palette.set('B', Theme::color(rgb));
    PixelSprite::append(va, StarArt::ROWS, Theme::STAR_GRID7, palette,
                        static_cast<float>(x), static_cast<float>(y),
                        Theme::STAR_SCALE);
}

static void drawEmptyStar(sf::VertexArray& va, int x, int y) {
    char cells[Theme::STAR_GRID7][Theme::STAR_GRID7 + 1];
    const char* rows[Theme::STAR_GRID7];
    for (int r = 0; r < Theme::STAR_GRID7; ++r) {
        for (int c = 0; c < Theme::STAR_GRID7; ++c) {
            bool outline = false;
            if (StarArt::ROWS[r][c] == 'B') {
                outline = r == 0 || StarArt::ROWS[r - 1][c] != 'B' ||
                          r == Theme::STAR_GRID7 - 1 ||
                          StarArt::ROWS[r + 1][c] != 'B' ||
                          c == 0 || StarArt::ROWS[r][c - 1] != 'B' ||
                          c == Theme::STAR_GRID7 - 1 ||
                          StarArt::ROWS[r][c + 1] != 'B';
            }
            cells[r][c] = outline ? 'B' : '.';
        }
        cells[r][Theme::STAR_GRID7] = '\0';
        rows[r] = cells[r];
    }
    SpritePalette palette;
    palette.set('B', Theme::color(Theme::STAR_EMPTY));
    PixelSprite::append(va, rows, Theme::STAR_GRID7, palette,
                        static_cast<float>(x), static_cast<float>(y),
                        Theme::STAR_SCALE);
}

static void appendSparkleBurst(sf::VertexArray& va, int cx, int cy,
                               float elapsed, int popMs) {
    const int age = static_cast<int>(elapsed * 1000.0f) - popMs;
    if (age < 0 || age >= Theme::RESULT_SPARKLE_MS) {
        return;
    }
    const int step = age * Theme::RESULT_SPARKLE_STEPS /
                     Theme::RESULT_SPARKLE_MS;
    const int reach = (step + 1) * (Theme::RESULT_SPARKLE_REACH /
                                    Theme::RESULT_SPARKLE_STEPS);
    const int alpha = 255 - step * (255 / Theme::RESULT_SPARKLE_STEPS);
    const int half = Theme::RESULT_SPARKLE_SIZE / 2;
    for (int i = 0; i < Theme::RESULT_SPARKLE_COUNT; ++i) {
        const int x = cx + SparkDir::DX[i] * reach - half;
        const int y = cy + SparkDir::DY[i] * reach - half;
        PixelSprite::quad(va, static_cast<float>(x), static_cast<float>(y),
                          static_cast<float>(x + Theme::RESULT_SPARKLE_SIZE),
                          static_cast<float>(y + Theme::RESULT_SPARKLE_SIZE),
                          withAlpha(RainbowArt::COLORS[i], alpha));
    }
}

static void appendConfetti(sf::VertexArray& va, float elapsed) {
    const int spanX = Theme::WINDOW_WIDTH - Theme::RESULT_CONFETTI_SIZE;
    const int wrapSpan = Theme::WINDOW_HEIGHT + Theme::RESULT_CONFETTI_WRAP;
    for (int i = 0; i < Theme::RESULT_CONFETTI_COUNT; ++i) {
        int x = hashIndex(i, 1) % spanX +
                steppedSway(static_cast<int>(elapsed * 1000.0f) /
                                Theme::RESULT_CONFETTI_STEP_MS +
                            hashIndex(i, 4));
        if (x < 0) {
            x = 0;
        }
        if (x > spanX) {
            x = spanX;
        }
        const int speed = Theme::RESULT_CONFETTI_MIN_SPEED +
                          hashIndex(i, 2) % Theme::RESULT_CONFETTI_SPEED_SPAN;
        int y = hashIndex(i, 3) % wrapSpan +
                static_cast<int>(std::lround(static_cast<float>(speed) *
                                             elapsed));
        y %= wrapSpan;
        if (y < 0) {
            y += wrapSpan;
        }
        y -= Theme::RESULT_CONFETTI_WRAP;
        const int size = Theme::RESULT_CONFETTI_SIZE;
        PixelSprite::quad(va, static_cast<float>(x), static_cast<float>(y),
                          static_cast<float>(x + size),
                          static_cast<float>(y + size),
                          Theme::color(RainbowArt::COLORS[
                              hashIndex(i, 5) % 7]));
    }
}

ResultScreen::ResultScreen()
    : fontOk(false), pending(ScreenId::STAY), mouseX(-1), mouseY(-1) {
    fontOk = font.openFromFile(Theme::FONT_REGULAR);
    if (fontOk) {
        font.setSmooth(false);
    }
}

void ResultScreen::onEnter(GameState& state) {
    pending = ScreenId::STAY;
    enterClock.restart();
    if (!state.hasResult) {
        return;
    }
    const int index = GameState::campaignIndex(state.currentAct,
                                                state.currentLevel);
    state.recordStars(index, state.lastResult.stars);
}

bool ResultScreen::nextEnabled(const GameState& state) const {
    if (!state.hasResult) {
        return false;
    }
    if (state.lastResult.status == MissionStatus::FAILED) {
        return false;
    }
    if (state.currentAct >= 5 && state.currentLevel >= 2) {
        return false;
    }
    return true;
}

void ResultScreen::choose(int action, GameState& state) {
    if (pending != ScreenId::STAY) {
        return;
    }
    if (action == ButtonAction::RETRY) {
        pending = ScreenId::LEVEL;
        return;
    }
    if (action == ButtonAction::MENU) {
        pending = ScreenId::MENU;
        return;
    }
    if (!nextEnabled(state)) {
        return;
    }
    if (state.currentAct >= 5 && state.currentLevel >= 2) {
        pending = ScreenId::MAP;
        return;
    }
    if (state.currentLevel < 2) {
        state.currentLevel += 1;
    } else {
        state.currentAct += 1;
        state.currentLevel = 1;
    }
    pending = ScreenId::LEVEL;
}

void ResultScreen::handleEvent(const sf::Event& event, GameState& state) {
    if (const auto* move = event.getIf<sf::Event::MouseMoved>()) {
        mouseX = move->position.x;
        mouseY = move->position.y;
        return;
    }
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Num1 ||
            key->code == sf::Keyboard::Key::Numpad1) {
            choose(ButtonAction::RETRY, state);
        } else if (key->code == sf::Keyboard::Key::Num2 ||
                   key->code == sf::Keyboard::Key::Numpad2) {
            choose(ButtonAction::NEXT, state);
        } else if (key->code == sf::Keyboard::Key::Num3 ||
                   key->code == sf::Keyboard::Key::Numpad3) {
            choose(ButtonAction::MENU, state);
        }
        return;
    }
    const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>();
    if (mouse == nullptr || mouse->button != sf::Mouse::Button::Left) {
        return;
    }
    ButtonSlot slots[3];
    setButtons(slots);
    for (int i = 0; i < 3; ++i) {
        if (inside(mouse->position.x, mouse->position.y, slots[i])) {
            choose(slots[i].action, state);
            return;
        }
    }
}

void ResultScreen::update(float, GameState&) {
    // No per-frame state: drawing and input handle this screen.
}

int ResultScreen::nextScreen() const {
    return pending;
}

static void drawRow(sf::RenderWindow& window, const sf::Font& font,
                    const char* label, const char* value, int x, int y,
                    int labelColor, int valueColor, unsigned int size) {
    paint(window, font, label, size, x, y, labelColor);
    const int valueX = x + textWidth(font, label, size) + Theme::FONT_TAG / 2;
    paint(window, font, value, size, valueX, y, valueColor);
}

void ResultScreen::draw(sf::RenderWindow& window, const GameState& state) {
    const float elapsed = enterClock.getElapsedTime().asSeconds();
    const LevelView& result = state.lastResult;
    const bool success = state.hasResult &&
                         result.status == MissionStatus::SUCCESS;
    const bool failure = state.hasResult &&
                         result.status == MissionStatus::FAILED;

    window.clear(Theme::color(Theme::BACKGROUND));
    BackgroundScene::draw(window, elapsed, Theme::WINDOW_WIDTH,
                          Theme::WINDOW_HEIGHT, success ? 0 : 1);

    if (success) {
        sf::VertexArray confetti(sf::PrimitiveType::Triangles);
        appendConfetti(confetti, elapsed);
        window.draw(confetti);
    }

    const int cx = Theme::RESULT_CARD_X;
    const int cy = Theme::RESULT_CARD_Y;
    const int cw = Theme::RESULT_CARD_W;
    const int ch = Theme::RESULT_CARD_H;
    const int pad = Theme::RESULT_CARD_PAD;
    const int borderColor = failure ? Theme::ACCENT_MAGENTA
                                    : Theme::ACCENT_GOLD;

    sf::VertexArray card(sf::PrimitiveType::Triangles);
    appendRect(card, cx + Theme::RESULT_CARD_SHADOW,
               cy + Theme::RESULT_CARD_SHADOW, cw, ch,
               Theme::color(Theme::RESULT_CARD_SHADE));
    appendRect(card, cx, cy, cw, ch, Theme::color(Theme::PANEL2_FILL));
    appendFrame(card, cx, cy, cw, ch, Theme::RESULT_CARD_BORDER,
                Theme::color(borderColor));
    window.draw(card);

    if (!fontOk) {
        return;
    }

    const char* banner = "NO RESULT";
    int bannerColor = Theme::TEXT;
    if (success) {
        banner = "MISSION COMPLETE";
        bannerColor = Theme::ACCENT_GOLD;
    } else if (failure) {
        banner = "MISSION FAILED";
        bannerColor = Theme::ACCENT_MAGENTA;
    }
    int bannerSize = Theme::RESULT_BANNER_SIZE;
    if (textWidth(font, banner, static_cast<unsigned int>(bannerSize)) >
        cw - pad * 2) {
        bannerSize = Theme::RESULT_BANNER_SMALL;
    }
    int bounceStep = static_cast<int>(elapsed * 1000.0f) *
                     Theme::RESULT_BANNER_STEPS / Theme::RESULT_BANNER_MS;
    if (bounceStep > Theme::RESULT_BANNER_STEPS - 1) {
        bounceStep = Theme::RESULT_BANNER_STEPS - 1;
    }
    const int bounce = (Theme::RESULT_BANNER_STEPS - 1 - bounceStep) *
                       (Theme::RESULT_BANNER_BOUNCE /
                        (Theme::RESULT_BANNER_STEPS - 1));
    const int bannerY = cy + pad + bounce;
    paint(window, font, banner, static_cast<unsigned int>(bannerSize),
          cx + (cw - textWidth(font, banner,
                               static_cast<unsigned int>(bannerSize))) / 2,
          bannerY, bannerColor);

    int earned = 0;
    if (state.hasResult) {
        earned = result.stars;
    }
    if (earned < 0) {
        earned = 0;
    }
    if (earned > Theme::STAR_MAX) {
        earned = Theme::STAR_MAX;
    }
    const int starSize = Theme::STAR_GRID7 * Theme::STAR_SCALE;
    const int starsWidth = (Theme::STAR_MAX - 1) *
                           Theme::RESULT_STAR_SPACING + starSize;
    const int starsX = cx + (cw - starsWidth) / 2;
    const int starsY = cy + pad + Theme::RESULT_BANNER_SIZE +
                       Theme::FONT_PANEL_BODY;

    sf::VertexArray stars(sf::PrimitiveType::Triangles);
    sf::VertexArray sparkles(sf::PrimitiveType::Triangles);
    for (int i = 0; i < Theme::STAR_MAX; ++i) {
        const int sx = starsX + i * Theme::RESULT_STAR_SPACING;
        const int popAt = i * Theme::STAR_POP_MS;
        if (i < earned &&
            static_cast<int>(elapsed * 1000.0f) >= popAt) {
            drawStar(stars, sx, starsY, Theme::ACCENT_GOLD);
            appendSparkleBurst(sparkles, sx + starSize / 2,
                               starsY + starSize / 2, elapsed, popAt);
        } else {
            drawEmptyStar(stars, sx, starsY);
        }
    }
    window.draw(stars);
    window.draw(sparkles);

    char starCount[16];
    char starTotal[16];
    writeInt(starCount, earned);
    writeInt(starTotal, Theme::STAR_MAX);
    const std::string starLabel = std::string("STARS ") + starCount + "/" +
                                  starTotal;
    const unsigned int headSize =
        static_cast<unsigned int>(Theme::FONT_HEADING);
    paint(window, font, starLabel, headSize,
          cx + (cw - textWidth(font, starLabel, headSize)) / 2,
          starsY + starSize + Theme::FONT_TAG / 2, Theme::ACCENT_GOLD);

    int rowY = starsY + starSize + Theme::FONT_TAG / 2 +
               Theme::FONT_HEADING + Theme::FONT_PANEL_BODY;
    const unsigned int bodySize =
        static_cast<unsigned int>(Theme::FONT_PANEL_BODY);
    const int rowX = cx + pad;
    if (state.hasResult) {
        if (result.capacity > 0) {
            char heat[16];
            char cap[16];
            writeInt(heat, result.heat);
            writeInt(cap, result.capacity);
            const std::string value = std::string(heat) + "/" + cap;
            drawRow(window, font, "HEAT ", value.c_str(), rowX, rowY,
                    Theme::ACCENT_ORANGE, Theme::TEXT, bodySize);
            rowY += Theme::RESULT_ROW_STEP;
        }
        if (result.mistakeBudget > 0) {
            char mistakes[16];
            char budget[16];
            writeInt(mistakes, result.mistakes);
            writeInt(budget, result.mistakeBudget);
            const std::string value = std::string(mistakes) + "/" + budget;
            drawRow(window, font, "MISTAKES ", value.c_str(), rowX, rowY,
                    Theme::ACCENT_ORANGE, Theme::TEXT, bodySize);
            rowY += Theme::RESULT_ROW_STEP;
        }
        if (!result.referenceAnswer.empty()) {
            drawRow(window, font, "ANSWER ", result.referenceAnswer.c_str(),
                    rowX, rowY, Theme::ACCENT_TEAL, Theme::TEXT, bodySize);
            rowY += Theme::RESULT_ROW_STEP;
        }
        if (!result.complexity.empty() && rowY < cy + ch - pad) {
            drawRow(window, font, "COST ", result.complexity.c_str(), rowX,
                    rowY, Theme::ACCENT_TEAL, Theme::DIM_TEXT, bodySize);
            rowY += Theme::RESULT_ROW_STEP;
        }
        if (!result.explanation.empty() && rowY < cy + ch - pad) {
            const int insetX = cx + pad;
            const int insetW = cw - pad * 2;
            const int insetH = cy + ch - pad - rowY;
            sf::VertexArray inset(sf::PrimitiveType::Triangles);
            appendRect(inset, insetX, rowY, insetW, insetH,
                       Theme::color(Theme::CANVAS_FILL));
            appendFrame(inset, insetX, rowY, insetW, insetH,
                        Theme::RESULT_CARD_BORDER,
                        Theme::color(Theme::MAZE_OUTLINE));
            window.draw(inset);

            std::string lines[Theme::EXPLANATION_LINES];
            const int innerW = insetW - Theme::RESULT_INSET_MARGIN;
            const int count = wrapText(font, result.explanation, bodySize,
                                       innerW, lines);
            const int lineStep = static_cast<int>(bodySize) +
                                 Theme::FONT_TAG / 2;
            for (int i = 0; i < count; ++i) {
                paint(window, font, lines[i], bodySize,
                      insetX + Theme::RESULT_INSET_MARGIN / 2,
                      rowY + Theme::FONT_PANEL_BODY / 2 + i * lineStep,
                      Theme::DIM_TEXT);
            }
        }
    }

    ButtonSlot slots[3];
    setButtons(slots);
    const bool canNext = nextEnabled(state);
    for (int i = 0; i < 3; ++i) {
        const bool enabled = i != ButtonAction::NEXT || canNext;
        const bool hover = enabled &&
                           inside(mouseX, mouseY, slots[i]);
        sf::VertexArray button(sf::PrimitiveType::Triangles);
        appendRect(button, slots[i].x, slots[i].y, slots[i].w, slots[i].h,
                   Theme::color(Theme::PANEL2_FILL));
        appendFrame(button, slots[i].x, slots[i].y, slots[i].w, slots[i].h,
                    Theme::RESULT_CARD_BORDER,
                    Theme::color(enabled
                                     ? (hover ? Theme::TEXT
                                              : Theme::ACCENT_GOLD)
                                     : Theme::DIM_TEXT));
        window.draw(button);
        const int labelW = textWidth(font, slots[i].label, bodySize);
        paint(window, font, slots[i].label, bodySize,
              slots[i].x + (slots[i].w - labelW) / 2,
              slots[i].y + (slots[i].h - static_cast<int>(bodySize)) / 2,
              enabled ? Theme::TEXT : Theme::DIM_TEXT);
    }
}
