#include "gui/screens/ResultScreen.h"

#include "gui/core/EdgeArt.h"
#include "gui/core/Theme.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include <cmath>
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

static void setButtons(ButtonSlot out[3]) {
    const int w = Theme::FONT_SCREEN_TITLE * 8;
    const int h = Theme::FONT_HEADING * 2;
    const int gap = Theme::FONT_PANEL_BODY;
    const int y = Theme::WINDOW_HEIGHT - Theme::FONT_SCREEN_TITLE - h;
    const int total = w * 3 + gap * 2;
    int x = (Theme::WINDOW_WIDTH - total) / 2;
    out[0] = {x, y, w, h, "Retry", ButtonAction::RETRY};
    x += w + gap;
    out[1] = {x, y, w, h, "Next level", ButtonAction::NEXT};
    x += w + gap;
    out[2] = {x, y, w, h, "Menu", ButtonAction::MENU};
}

static bool inside(int px, int py, const ButtonSlot& slot) {
    return px >= slot.x && px < slot.x + slot.w && py >= slot.y && py < slot.y + slot.h;
}

static int textWidth(const sf::Font& font, const std::string& text, unsigned int size) {
    sf::Text label(font, text, size);
    return static_cast<int>(std::ceil(label.getLocalBounds().size.x));
}

static std::string fitWidth(const sf::Font& font, const std::string& text,
                            unsigned int size, int maxWidth) {
    if (maxWidth <= 0) {
        return "";
    }
    if (textWidth(font, text, size) <= maxWidth) {
        return text;
    }
    const std::string dots = "...";
    if (textWidth(font, dots, size) > maxWidth) {
        return "";
    }
    std::string kept;
    const int count = static_cast<int>(text.size());
    for (int i = 0; i < count; ++i) {
        kept.push_back(text[static_cast<std::string::size_type>(i)]);
        if (textWidth(font, kept + dots, size) > maxWidth) {
            kept.pop_back();
            break;
        }
    }
    return kept + dots;
}

static void paint(sf::RenderWindow& window, const sf::Font& font,
                  const std::string& text, unsigned int size, int x, int y, int rgb) {
    sf::Text label(font, text, size);
    const sf::FloatRect bounds = label.getLocalBounds();
    const int tx = x - static_cast<int>(std::round(bounds.position.x));
    const int ty = y - static_cast<int>(std::round(bounds.position.y));
    label.setFillColor(Theme::color(rgb));
    label.setPosition(sf::Vector2f(static_cast<float>(tx), static_cast<float>(ty)));
    window.draw(label);
}

static void paintBox(sf::RenderWindow& window, int x, int y, int w, int h) {
    sf::VertexArray box(sf::PrimitiveType::Triangles);
    EdgeArt::appendTagBox(box,
                           static_cast<float>(x) + static_cast<float>(w) / 2.0f,
                           static_cast<float>(y) + static_cast<float>(h) / 2.0f,
                           static_cast<float>(w),
                           static_cast<float>(h));
    window.draw(box);
}

static void drawStar(sf::RenderWindow& window, int x, int y, int size, bool filled) {
    if (filled) {
        sf::RectangleShape block(sf::Vector2f(static_cast<float>(size), static_cast<float>(size)));
        block.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
        block.setFillColor(Theme::color(Theme::VERTEX_ACCEPTED));
        window.draw(block);
        return;
    }
    const int edge = Theme::BEVEL * 2;
    sf::RectangleShape side(sf::Vector2f(static_cast<float>(size), static_cast<float>(edge)));
    side.setFillColor(Theme::color(Theme::DIM_TEXT));
    side.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
    window.draw(side);
    side.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y + size - edge)));
    window.draw(side);
    side.setSize(sf::Vector2f(static_cast<float>(edge), static_cast<float>(size)));
    side.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
    window.draw(side);
    side.setPosition(sf::Vector2f(static_cast<float>(x + size - edge), static_cast<float>(y)));
    window.draw(side);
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

static std::string pairLine(const char* label, int left, int right) {
    char a[16];
    char b[16];
    writeInt(a, left);
    writeInt(b, right);
    std::string line = label;
    line += a;
    line += " / ";
    line += b;
    return line;
}

ResultScreen::ResultScreen() : fontOk(false), pending(ScreenId::STAY) {
    fontOk = font.openFromFile(Theme::FONT_REGULAR);
    if (fontOk) {
        font.setSmooth(false);
    }
}

void ResultScreen::onEnter(GameState& state) {
    pending = ScreenId::STAY;
    if (!state.hasResult) {
        return;
    }
    const int index = GameState::campaignIndex(state.currentAct, state.currentLevel);
    state.recordStars(index, state.lastResult.stars);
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
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Num1 || key->code == sf::Keyboard::Key::Numpad1) {
            choose(ButtonAction::RETRY, state);
        } else if (key->code == sf::Keyboard::Key::Num2 || key->code == sf::Keyboard::Key::Numpad2) {
            choose(ButtonAction::NEXT, state);
        } else if (key->code == sf::Keyboard::Key::Num3 || key->code == sf::Keyboard::Key::Numpad3) {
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
}

int ResultScreen::nextScreen() const {
    return pending;
}

void ResultScreen::draw(sf::RenderWindow& window, const GameState& state) {
    const int margin = Theme::FONT_SCREEN_TITLE;
    ButtonSlot slots[3];
    setButtons(slots);
    const int panelTop = margin;
    const int panelBottom = slots[0].y - margin;
    const int panelH = panelBottom - panelTop;
    if (panelH > 0) {
        paintBox(window, margin, panelTop, Theme::WINDOW_WIDTH - margin * 2, panelH);
    }

    if (!fontOk) {
        return;
    }

    const unsigned int titleSize = static_cast<unsigned int>(Theme::FONT_SCREEN_TITLE);
    const unsigned int bodySize = static_cast<unsigned int>(Theme::FONT_PANEL_BODY);
    const int pad = Theme::FONT_PANEL_BODY;
    const int textX = margin + pad;
    const int maxW = Theme::WINDOW_WIDTH - margin * 2 - pad * 2;
    int y = panelTop + pad;

    const LevelView& result = state.lastResult;
    const char* banner = "No result";
    int bannerColor = Theme::TEXT;
    if (state.hasResult && result.status == MissionStatus::SUCCESS) {
        banner = "Success";
        bannerColor = Theme::VERTEX_ACCEPTED;
    } else if (state.hasResult && result.status == MissionStatus::FAILED) {
        banner = "Failed";
        bannerColor = Theme::VERTEX_REJECTED;
    }
    paint(window, font, banner, titleSize, textX, y, bannerColor);
    y += static_cast<int>(titleSize) + pad;

    int stars = 0;
    if (state.hasResult) {
        stars = result.stars;
    }
    if (stars < 0) {
        stars = 0;
    }
    if (stars > 3) {
        stars = 3;
    }
    const int starSize = Theme::FONT_SCREEN_TITLE;
    for (int i = 0; i < 3; ++i) {
        const int sx = textX + i * (starSize + pad);
        drawStar(window, sx, y, starSize, i < stars);
    }
    y += starSize + pad;

    if (state.hasResult && result.capacity > 0) {
        paint(window, font, fitWidth(font, pairLine("Heat: ", result.heat, result.capacity), bodySize, maxW),
              bodySize, textX, y, Theme::TEXT);
        y += static_cast<int>(bodySize) + pad;
    }
    if (state.hasResult && result.mistakeBudget > 0) {
        paint(window, font, fitWidth(font, pairLine("Mistakes: ", result.mistakes, result.mistakeBudget), bodySize, maxW),
              bodySize, textX, y, Theme::TEXT);
        y += static_cast<int>(bodySize) + pad;
    }
    if (state.hasResult && !result.referenceAnswer.empty()) {
        paint(window, font, "Answer", bodySize, textX, y, Theme::DIM_TEXT);
        y += static_cast<int>(bodySize);
        paint(window, font, fitWidth(font, result.referenceAnswer, bodySize, maxW),
              bodySize, textX, y, Theme::TEXT);
        y += static_cast<int>(bodySize) + pad;
    }
    if (state.hasResult && !result.explanation.empty()) {
        paint(window, font, "Explanation", bodySize, textX, y, Theme::DIM_TEXT);
        y += static_cast<int>(bodySize);
        paint(window, font, fitWidth(font, result.explanation, bodySize, maxW),
              bodySize, textX, y, Theme::TEXT);
    }

    for (int i = 0; i < 3; ++i) {
        paintBox(window, slots[i].x, slots[i].y, slots[i].w, slots[i].h);
        const int labelW = textWidth(font, slots[i].label, bodySize);
        const int lx = slots[i].x + (slots[i].w - labelW) / 2;
        const int ly = slots[i].y + (slots[i].h - static_cast<int>(bodySize)) / 2;
        paint(window, font, slots[i].label, bodySize, lx, ly, Theme::TEXT);
    }
}
