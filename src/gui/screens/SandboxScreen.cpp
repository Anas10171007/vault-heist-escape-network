#include "gui/screens/SandboxScreen.h"

#include "gui/core/BackgroundScene.h"
#include "gui/core/EdgeArt.h"
#include "gui/core/Theme.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include <cmath>
#include <string>

struct SandboxPreset {
    int act;
    int level;
    const char* graphName;
    const char* algoName;
};

static const SandboxPreset PRESETS[] = {
    {1, 1, "City map 1.1", "Graph read"},
    {3, 1, "Tunnel 3.1", "Kruskal"},
    {3, 2, "District 3.2", "Prim"},
    {5, 1, "Weak point 5.1", "Bridges / cuts"},
    {5, 2, "Capacity 5.2", "Edmonds-Karp"},
};
static constexpr int PRESET_COUNT = 5;

struct SandboxAction {
    static constexpr int PREV = 0;
    static constexpr int NEXT = 1;
    static constexpr int RUN = 2;
    static constexpr int BACK = 3;
};

struct SandboxButton {
    int x;
    int y;
    int w;
    int h;
    const char* label;
    int action;
};

static void setButtons(SandboxButton out[4]) {
    const int w = Theme::FONT_SCREEN_TITLE * 6;
    const int h = Theme::FONT_HEADING * 2;
    const int gap = Theme::FONT_PANEL_BODY;
    const int y = Theme::WINDOW_HEIGHT - Theme::FONT_SCREEN_TITLE - h;
    int x = (Theme::WINDOW_WIDTH - (w * 4 + gap * 3)) / 2;
    out[0] = {x, y, w, h, "Prev", SandboxAction::PREV};
    x += w + gap;
    out[1] = {x, y, w, h, "Next", SandboxAction::NEXT};
    x += w + gap;
    out[2] = {x, y, w, h, "Run", SandboxAction::RUN};
    x += w + gap;
    out[3] = {x, y, w, h, "Menu", SandboxAction::BACK};
}

static bool inside(int px, int py, const SandboxButton& slot) {
    return px >= slot.x && px < slot.x + slot.w && py >= slot.y && py < slot.y + slot.h;
}

static void paint(sf::RenderWindow& window, const sf::Font& font,
                  const std::string& text, unsigned int size, int x, int y, int rgb) {
    sf::Text label(font, text, size);
    const sf::FloatRect bounds = label.getLocalBounds();
    label.setFillColor(Theme::color(rgb));
    label.setPosition(sf::Vector2f(
        static_cast<float>(x - static_cast<int>(std::round(bounds.position.x))),
        static_cast<float>(y - static_cast<int>(std::round(bounds.position.y)))));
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

SandboxScreen::SandboxScreen()
    : fontOk(false), pending(ScreenId::STAY), selected(0) {
    fontOk = font.openFromFile(Theme::FONT_REGULAR);
    if (fontOk) {
        font.setSmooth(false);
    }
}

void SandboxScreen::onEnter(GameState&) {
    pending = ScreenId::STAY;
}

void SandboxScreen::choose(int action, GameState& state) {
    if (pending != ScreenId::STAY) {
        return;
    }
    if (action == SandboxAction::PREV) {
        selected = (selected + PRESET_COUNT - 1) % PRESET_COUNT;
        return;
    }
    if (action == SandboxAction::NEXT) {
        selected = (selected + 1) % PRESET_COUNT;
        return;
    }
    if (action == SandboxAction::BACK) {
        pending = ScreenId::MENU;
        return;
    }
    state.currentAct = PRESETS[selected].act;
    state.currentLevel = PRESETS[selected].level;
    pending = ScreenId::LEVEL;
}

void SandboxScreen::handleEvent(const sf::Event& event, GameState& state) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
            choose(SandboxAction::BACK, state);
        } else if (key->code == sf::Keyboard::Key::Left) {
            choose(SandboxAction::PREV, state);
        } else if (key->code == sf::Keyboard::Key::Right) {
            choose(SandboxAction::NEXT, state);
        } else if (key->code == sf::Keyboard::Key::Enter ||
                   key->code == sf::Keyboard::Key::Space) {
            choose(SandboxAction::RUN, state);
        }
        return;
    }
    const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>();
    if (mouse == nullptr || mouse->button != sf::Mouse::Button::Left) {
        return;
    }
    SandboxButton slots[4];
    setButtons(slots);
    for (int i = 0; i < 4; ++i) {
        if (inside(mouse->position.x, mouse->position.y, slots[i])) {
            choose(slots[i].action, state);
            return;
        }
    }
}

void SandboxScreen::update(float, GameState&) {
    // No per-frame state: drawing and input handle this screen.
}

int SandboxScreen::nextScreen() const {
    return pending;
}

void SandboxScreen::draw(sf::RenderWindow& window, const GameState&) {
    BackgroundScene::draw(window, 0.0f, Theme::WINDOW_WIDTH, Theme::WINDOW_HEIGHT, 0);
    if (!fontOk) {
        return;
    }
    paint(window, font, "GRAPH SANDBOX", Theme::FONT_SCREEN_TITLE,
          Theme::FONT_SCREEN_TITLE, Theme::FONT_SCREEN_TITLE, Theme::TEXT);
    paint(window, font, "Pick a preset graph and algorithm, then Run",
          Theme::FONT_PANEL_BODY, Theme::FONT_SCREEN_TITLE,
          Theme::FONT_SCREEN_TITLE * 2, Theme::DIM_TEXT);

    const SandboxPreset& preset = PRESETS[selected];
    const int boxW = Theme::FONT_SCREEN_TITLE * 16;
    const int boxH = Theme::FONT_HEADING * 8;
    const int boxX = (Theme::WINDOW_WIDTH - boxW) / 2;
    const int boxY = Theme::WINDOW_HEIGHT / 3;
    paintBox(window, boxX, boxY, boxW, boxH);
    paint(window, font, std::string("Graph: ") + preset.graphName,
          Theme::FONT_HEADING, boxX + Theme::FONT_PANEL_BODY,
          boxY + Theme::FONT_PANEL_BODY, Theme::TEXT);
    paint(window, font, std::string("Algorithm: ") + preset.algoName,
          Theme::FONT_HEADING, boxX + Theme::FONT_PANEL_BODY,
          boxY + Theme::FONT_PANEL_BODY * 4, Theme::VERTEX_CURRENT);
    paint(window, font, "Reuses the level screen for Run / Step",
          Theme::FONT_PANEL_BODY, boxX + Theme::FONT_PANEL_BODY,
          boxY + boxH - Theme::FONT_PANEL_BODY * 3, Theme::DIM_TEXT);

    SandboxButton slots[4];
    setButtons(slots);
    for (int i = 0; i < 4; ++i) {
        paintBox(window, slots[i].x, slots[i].y, slots[i].w, slots[i].h);
        paint(window, font, slots[i].label, Theme::FONT_HEADING,
              slots[i].x + Theme::FONT_PANEL_BODY,
              slots[i].y + Theme::FONT_PANEL_BODY / 2, Theme::TEXT);
    }
}
