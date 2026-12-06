#include "gui/screens/InstructionsScreen.h"

#include "gui/core/EdgeArt.h"
#include "gui/core/SpriteArt.h"
#include "gui/core/Theme.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include <cmath>
#include <string>

struct BackButton {
    int x;
    int y;
    int w;
    int h;
};

static BackButton backSlot() {
    const int w = Theme::FONT_SCREEN_TITLE * 6;
    const int h = Theme::FONT_HEADING * 2;
    const int x = (Theme::WINDOW_WIDTH - w) / 2;
    const int y = Theme::WINDOW_HEIGHT - Theme::FONT_SCREEN_TITLE - h;
    return {x, y, w, h};
}

static bool inside(int px, int py, const BackButton& slot) {
    return px >= slot.x && px < slot.x + slot.w && py >= slot.y && py < slot.y + slot.h;
}

static int textWidth(const sf::Font& font, const std::string& text, unsigned int size) {
    sf::Text label(font, text, size);
    return static_cast<int>(std::ceil(label.getLocalBounds().size.x));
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

static int line(sf::RenderWindow& window, const sf::Font& font,
                const char* text, unsigned int size, int x, int y, int rgb) {
    paint(window, font, text, size, x, y, rgb);
    return y + static_cast<int>(size) + Theme::FONT_TAG;
}

InstructionsScreen::InstructionsScreen() : fontOk(false), pending(ScreenId::STAY) {
    fontOk = font.openFromFile(Theme::FONT_REGULAR);
    if (fontOk) {
        font.setSmooth(false);
    }
}

void InstructionsScreen::onEnter(GameState&) {
    pending = ScreenId::STAY;
}

void InstructionsScreen::goMenu() {
    if (pending == ScreenId::STAY) {
        pending = ScreenId::MENU;
    }
}

void InstructionsScreen::handleEvent(const sf::Event& event, GameState&) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape ||
            key->code == sf::Keyboard::Key::Enter ||
            key->code == sf::Keyboard::Key::Num1 ||
            key->code == sf::Keyboard::Key::Numpad1) {
            goMenu();
        }
        return;
    }
    const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>();
    if (mouse == nullptr || mouse->button != sf::Mouse::Button::Left) {
        return;
    }
    const BackButton slot = backSlot();
    if (inside(mouse->position.x, mouse->position.y, slot)) {
        goMenu();
    }
}

void InstructionsScreen::update(float, GameState&) {
    // No per-frame state: drawing and input handle this screen.
}

int InstructionsScreen::nextScreen() const {
    return pending;
}

void InstructionsScreen::draw(sf::RenderWindow& window, const GameState&) {
    window.clear(Theme::color(Theme::BACKGROUND));

    const BackButton slot = backSlot();
    const int margin = Theme::FONT_PANEL_BODY;
    const int left = margin * 2;
    int y = margin * 2;

    if (fontOk) {
        const unsigned int titleSize = static_cast<unsigned int>(Theme::FONT_SCREEN_TITLE);
        const unsigned int headSize = static_cast<unsigned int>(Theme::FONT_HEADING);
        const unsigned int bodySize = static_cast<unsigned int>(Theme::FONT_PANEL_BODY);

        y = line(window, font, "Instructions", titleSize, left, y, Theme::TEXT);
        y += margin;

        y = line(window, font, "Controls", headSize, left, y, Theme::TEXT);
        y = line(window, font, "Run: play the algorithm to the end", bodySize, left, y, Theme::DIM_TEXT);
        y = line(window, font, "Step: show the next state", bodySize, left, y, Theme::DIM_TEXT);
        y = line(window, font, "Restart: restore the level", bodySize, left, y, Theme::DIM_TEXT);
        y = line(window, font, "Click a vertex or edge when the mission asks", bodySize, left, y, Theme::DIM_TEXT);
        y = line(window, font, "Esc: return to the previous screen", bodySize, left, y, Theme::DIM_TEXT);
        y = line(window, font, "Sandbox: run a preset graph with its algorithm", bodySize, left, y, Theme::DIM_TEXT);
        y += margin;

        y = line(window, font, "Heat and stars", headSize, left, y, Theme::TEXT);
        y = line(window, font, "3: optimal result, no mistakes", bodySize, left, y, Theme::DIM_TEXT);
        y = line(window, font, "2: within 1.25x, at most 1 mistake", bodySize, left, y, Theme::DIM_TEXT);
        y = line(window, font, "1: finished within the budget", bodySize, left, y, Theme::DIM_TEXT);
        y = line(window, font, "0: failed or budget exhausted", bodySize, left, y, Theme::DIM_TEXT);
        y = line(window, font, "Route heat uses travel cost. Selection uses mistakes.", bodySize, left, y, Theme::DIM_TEXT);
        y = line(window, font, "Stars save to data/save so the map keeps progress.", bodySize, left, y, Theme::DIM_TEXT);
        y += margin;

        y = line(window, font, "State legend", headSize, left, y, Theme::TEXT);
    }

    sf::VertexArray sprites(sf::PrimitiveType::Triangles);
    const int scale = Theme::SPRITE_SCALE;
    const int spriteSize = Theme::SPRITE_SIZE;
    const int gap = Theme::FONT_PANEL_BODY;
    const int rowY = y;
    const int columns = Theme::LEGEND_COLUMNS;
    const int columnW = (Theme::WINDOW_WIDTH - left * 2) / columns;
    const int rowH = spriteSize + Theme::FONT_PANEL_BODY + Theme::FONT_TAG + gap;
    const char* names[Theme::STATE_COUNT] = {
        "UNUSED", "CURRENT", "FRONTIER", "VISITED", "ACCEPTED", "REJECTED"
    };
    for (int i = 0; i < Theme::STATE_COUNT; ++i) {
        const int row = i / columns;
        const int col = i % columns;
        const int x = left + col * columnW;
        const int top = rowY + row * rowH;
        SpriteArt::appendVertex(sprites, i,
                                static_cast<float>(x),
                                static_cast<float>(top),
                                scale, 1, SpriteArt::RIGHT);
        if (fontOk) {
            const unsigned int bodySize = static_cast<unsigned int>(Theme::FONT_PANEL_BODY);
            const char* tag = Theme::stateTag(i);
            std::string label;
            if (tag[0] != '\0') {
                label += tag;
                label += ' ';
            }
            label += names[i];
            paint(window, font, label, bodySize, x,
                  top + spriteSize + Theme::FONT_TAG, Theme::TEXT);
        }
    }
    window.draw(sprites);

    paintBox(window, slot.x, slot.y, slot.w, slot.h);
    if (fontOk) {
        const unsigned int bodySize = static_cast<unsigned int>(Theme::FONT_PANEL_BODY);
        const char* back = "Back";
        const int labelW = textWidth(font, back, bodySize);
        const int lx = slot.x + (slot.w - labelW) / 2;
        const int ly = slot.y + (slot.h - static_cast<int>(bodySize)) / 2;
        paint(window, font, back, bodySize, lx, ly, Theme::TEXT);
    }
}
