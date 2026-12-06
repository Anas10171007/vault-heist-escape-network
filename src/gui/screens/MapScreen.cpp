#include "gui/screens/MapScreen.h"

#include "gui/core/BackgroundScene.h"
#include "gui/core/EdgeArt.h"
#include "gui/core/Theme.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include <cmath>
#include <string>

struct LevelTile {
    int x;
    int y;
    int w;
    int h;
    int act;
    int level;
    int index;
};

static void setTiles(LevelTile out[10]) {
    // Five columns (acts). Each column has two stacked levels (.1 above .2).
    const int tileW = Theme::FONT_SCREEN_TITLE * 5;
    const int tileH = Theme::FONT_HEADING * 4;
    const int gapX = Theme::FONT_PANEL_BODY;
    const int gapY = Theme::FONT_PANEL_BODY * 2;
    const int startX = (Theme::WINDOW_WIDTH - (tileW * 5 + gapX * 4)) / 2;
    const int startY = Theme::FONT_SCREEN_TITLE * 3;

    for (int act = 1; act <= 5; ++act) {
        for (int level = 1; level <= 2; ++level) {
            const int index = GameState::campaignIndex(act, level);
            const int col = act - 1;
            const int row = level - 1;
            out[index].x = startX + col * (tileW + gapX);
            out[index].y = startY + row * (tileH + gapY);
            out[index].w = tileW;
            out[index].h = tileH;
            out[index].act = act;
            out[index].level = level;
            out[index].index = index;
        }
    }
}

static bool inside(int px, int py, const LevelTile& tile) {
    return px >= tile.x && px < tile.x + tile.w && py >= tile.y && py < tile.y + tile.h;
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

static void levelLabel(char* out, int act, int level) {
    out[0] = static_cast<char>('0' + act);
    out[1] = '.';
    out[2] = static_cast<char>('0' + level);
    out[3] = '\0';
}

MapScreen::MapScreen()
    : fontOk(false), pending(ScreenId::STAY), selected(0) {
    fontOk = font.openFromFile(Theme::FONT_REGULAR);
    if (fontOk) {
        font.setSmooth(false);
    }
}

void MapScreen::onEnter(GameState& state) {
    pending = ScreenId::STAY;
    const int index = GameState::campaignIndex(state.currentAct, state.currentLevel);
    if (index >= 0 && index < 10 && state.unlocked[index]) {
        selected = index;
        return;
    }
    selected = 0;
    for (int i = 0; i < 10; ++i) {
        if (state.unlocked[i]) {
            selected = i;
        }
    }
}

void MapScreen::goMenu() {
    if (pending == ScreenId::STAY) {
        pending = ScreenId::MENU;
    }
}

void MapScreen::moveSelection(int delta, const GameState& state) {
    int next = selected;
    for (int step = 0; step < 10; ++step) {
        next += delta;
        if (next < 0) {
            next = 9;
        }
        if (next > 9) {
            next = 0;
        }
        if (state.unlocked[next]) {
            selected = next;
            return;
        }
    }
}

void MapScreen::tryOpen(GameState& state) {
    if (pending != ScreenId::STAY) {
        return;
    }
    if (selected < 0 || selected >= 10) {
        return;
    }
    if (!state.unlocked[selected]) {
        return;
    }
    state.currentAct = selected / 2 + 1;
    state.currentLevel = selected % 2 + 1;
    pending = ScreenId::LEVEL;
}

void MapScreen::handleEvent(const sf::Event& event, GameState& state) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
            goMenu();
            return;
        }
        if (key->code == sf::Keyboard::Key::Enter ||
            key->code == sf::Keyboard::Key::Space) {
            tryOpen(state);
            return;
        }
        if (key->code == sf::Keyboard::Key::Left ||
            key->code == sf::Keyboard::Key::A) {
            moveSelection(-1, state);
            return;
        }
        if (key->code == sf::Keyboard::Key::Right ||
            key->code == sf::Keyboard::Key::D) {
            moveSelection(1, state);
            return;
        }
        if (key->code == sf::Keyboard::Key::Up ||
            key->code == sf::Keyboard::Key::W) {
            if (selected % 2 == 1) {
                moveSelection(-1, state);
            } else {
                moveSelection(-2, state);
            }
            return;
        }
        if (key->code == sf::Keyboard::Key::Down ||
            key->code == sf::Keyboard::Key::S) {
            if (selected % 2 == 0) {
                moveSelection(1, state);
            } else {
                moveSelection(2, state);
            }
            return;
        }
        return;
    }

    const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>();
    if (mouse == nullptr || mouse->button != sf::Mouse::Button::Left) {
        return;
    }
    LevelTile tiles[10];
    setTiles(tiles);
    for (int i = 0; i < 10; ++i) {
        if (!inside(mouse->position.x, mouse->position.y, tiles[i])) {
            continue;
        }
        selected = i;
        tryOpen(state);
        return;
    }
}

void MapScreen::update(float dt, GameState& state) {
    if (dt > 0.0f) {
        state.mapTime += dt;
    }
}

int MapScreen::nextScreen() const {
    return pending;
}

void MapScreen::draw(sf::RenderWindow& window, const GameState& state) {
    window.clear(Theme::color(Theme::BACKGROUND));
    BackgroundScene::draw(window, state.mapTime, Theme::WINDOW_WIDTH,
                          Theme::WINDOW_HEIGHT, 1);

    LevelTile tiles[10];
    setTiles(tiles);

    if (fontOk) {
        const unsigned int titleSize = static_cast<unsigned int>(Theme::FONT_SCREEN_TITLE);
        const unsigned int bodySize = static_cast<unsigned int>(Theme::FONT_PANEL_BODY);
        const char* title = "Campaign map";
        const int titleW = textWidth(font, title, titleSize);
        paint(window, font, title, titleSize,
              (Theme::WINDOW_WIDTH - titleW) / 2, Theme::FONT_PANEL_BODY * 2, Theme::TEXT);
        paint(window, font, "Enter or click an unlocked level. Esc: menu",
              bodySize, Theme::FONT_PANEL_BODY * 2,
              Theme::WINDOW_HEIGHT - Theme::FONT_SCREEN_TITLE, Theme::DIM_TEXT);
    }

    for (int i = 0; i < 10; ++i) {
        const LevelTile& tile = tiles[i];
        paintBox(window, tile.x, tile.y, tile.w, tile.h);

        if (i == selected) {
            sf::RectangleShape mark(sf::Vector2f(static_cast<float>(tile.w), 4.0f));
            mark.setPosition(sf::Vector2f(static_cast<float>(tile.x),
                                          static_cast<float>(tile.y)));
            mark.setFillColor(Theme::color(Theme::VERTEX_CURRENT));
            window.draw(mark);
        }

        if (!fontOk) {
            continue;
        }

        const unsigned int bodySize = static_cast<unsigned int>(Theme::FONT_PANEL_BODY);
        char name[4];
        levelLabel(name, tile.act, tile.level);

        const bool open = state.unlocked[i];
        const int textRgb = open ? Theme::TEXT : Theme::DIM_TEXT;
        const int nameW = textWidth(font, name, bodySize);
        paint(window, font, name, bodySize,
              tile.x + (tile.w - nameW) / 2,
              tile.y + Theme::FONT_PANEL_BODY,
              textRgb);

        if (!open) {
            paint(window, font, "Locked", bodySize,
                  tile.x + Theme::FONT_PANEL_BODY,
                  tile.y + tile.h - Theme::FONT_HEADING - Theme::FONT_PANEL_BODY,
                  Theme::DIM_TEXT);
            continue;
        }

        int stars = state.starsByLevel[i];
        if (stars < 0) {
            stars = 0;
        }
        if (stars > 3) {
            stars = 3;
        }
        const int starSize = Theme::FONT_PANEL_BODY;
        const int totalW = starSize * 3 + Theme::FONT_TAG * 2;
        int sx = tile.x + (tile.w - totalW) / 2;
        const int sy = tile.y + tile.h - starSize - Theme::FONT_PANEL_BODY;
        for (int s = 0; s < 3; ++s) {
            drawStar(window, sx, sy, starSize, s < stars);
            sx += starSize + Theme::FONT_TAG;
        }
    }
}
