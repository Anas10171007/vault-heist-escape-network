#include "gui/screens/MenuScreen.h"

#include "gui/core/BackgroundScene.h"
#include "gui/core/EdgeArt.h"
#include "gui/core/Theme.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include <cmath>
#include <string>

struct MenuAction {
    static constexpr int START = 0;
    static constexpr int SANDBOX = 1;
    static constexpr int INSTRUCTIONS = 2;
    static constexpr int EXIT = 3;
};

struct MenuButton {
    int x;
    int y;
    int w;
    int h;
    const char* label;
    int action;
};

static void setButtons(MenuButton out[4]) {
    const int w = Theme::FONT_SCREEN_TITLE * 10;
    const int h = Theme::FONT_HEADING * 2 + 4;
    const int gap = Theme::FONT_PANEL_BODY + 2;
    const int x = (Theme::WINDOW_WIDTH - w) / 2;
    int y = Theme::WINDOW_HEIGHT / 2 - h;
    out[0] = {x, y, w, h, "Start campaign", MenuAction::START};
    y += h + gap;
    out[1] = {x, y, w, h, "Graph sandbox", MenuAction::SANDBOX};
    y += h + gap;
    out[2] = {x, y, w, h, "Instructions", MenuAction::INSTRUCTIONS};
    y += h + gap;
    out[3] = {x, y, w, h, "Exit", MenuAction::EXIT};
}

static bool inside(int px, int py, const MenuButton& slot) {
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

MenuScreen::MenuScreen()
    : fontOk(false), pending(ScreenId::STAY), timeSeconds(0.0f) {
    fontOk = font.openFromFile(Theme::FONT_REGULAR);
    if (fontOk) {
        font.setSmooth(false);
    }
}

void MenuScreen::onEnter(GameState&) {
    pending = ScreenId::STAY;
}

void MenuScreen::choose(int action) {
    if (pending != ScreenId::STAY) {
        return;
    }
    if (action == MenuAction::START) {
        pending = ScreenId::MAP;
        return;
    }
    if (action == MenuAction::SANDBOX) {
        pending = ScreenId::SANDBOX;
        return;
    }
    if (action == MenuAction::INSTRUCTIONS) {
        pending = ScreenId::INSTRUCTIONS;
        return;
    }
    pending = ScreenId::QUIT;
}

void MenuScreen::drawBackground(sf::RenderTarget& target) {
    // Look v2 scene from Anas. dim=0 keeps the menu bright.
    BackgroundScene::draw(target, timeSeconds,
                          Theme::WINDOW_WIDTH, Theme::WINDOW_HEIGHT, 0);
}

void MenuScreen::handleEvent(const sf::Event& event, GameState&) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Num1 || key->code == sf::Keyboard::Key::Numpad1) {
            choose(MenuAction::START);
        } else if (key->code == sf::Keyboard::Key::Num2 || key->code == sf::Keyboard::Key::Numpad2) {
            choose(MenuAction::SANDBOX);
        } else if (key->code == sf::Keyboard::Key::Num3 || key->code == sf::Keyboard::Key::Numpad3) {
            choose(MenuAction::INSTRUCTIONS);
        } else if (key->code == sf::Keyboard::Key::Num4 || key->code == sf::Keyboard::Key::Numpad4 ||
                   key->code == sf::Keyboard::Key::Escape) {
            choose(MenuAction::EXIT);
        }
        return;
    }
    const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>();
    if (mouse == nullptr || mouse->button != sf::Mouse::Button::Left) {
        return;
    }
    MenuButton slots[4];
    setButtons(slots);
    for (int i = 0; i < 4; ++i) {
        if (inside(mouse->position.x, mouse->position.y, slots[i])) {
            choose(slots[i].action);
            return;
        }
    }
}

void MenuScreen::update(float dt, GameState&) {
    if (dt > 0.0f) {
        timeSeconds += dt;
    }
}

int MenuScreen::nextScreen() const {
    return pending;
}

void MenuScreen::draw(sf::RenderWindow& window, const GameState&) {
    drawBackground(window);

    MenuButton slots[4];
    setButtons(slots);

    if (fontOk) {
        const unsigned int titleSize = static_cast<unsigned int>(Theme::FONT_MENU_TITLE);
        const unsigned int bodySize = static_cast<unsigned int>(Theme::FONT_PANEL_BODY);
        const char* title = "Escape Network";
        const int titleW = textWidth(font, title, titleSize);
        const int titleX = (Theme::WINDOW_WIDTH - titleW) / 2;
        const int titleY = Theme::FONT_SCREEN_TITLE * 2;
        paint(window, font, title, titleSize, titleX, titleY, Theme::TEXT);

        for (int i = 0; i < 4; ++i) {
            paintBox(window, slots[i].x, slots[i].y, slots[i].w, slots[i].h);
            const int labelW = textWidth(font, slots[i].label, bodySize);
            const int lx = slots[i].x + (slots[i].w - labelW) / 2;
            const int ly = slots[i].y + (slots[i].h - static_cast<int>(bodySize)) / 2;
            paint(window, font, slots[i].label, bodySize, lx, ly, Theme::TEXT);
        }
        return;
    }

    for (int i = 0; i < 4; ++i) {
        paintBox(window, slots[i].x, slots[i].y, slots[i].w, slots[i].h);
    }
}
