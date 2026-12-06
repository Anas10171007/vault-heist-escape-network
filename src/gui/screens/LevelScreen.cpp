#include "gui/screens/LevelScreen.h"

#include "game/AnimationController.h"
#include "game/ProgressSave.h"
#include "gui/core/BackgroundScene.h"
#include "gui/core/GraphRenderer.h"
#include "gui/core/PixelSprite.h"
#include "gui/core/SpriteArt.h"
#include "gui/core/Theme.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/System/Vector2.hpp>

#include <cstdint>
#include <cstdio>
#include <string>

struct Button {
    int x;
    int y;
    int w;
    int h;
    std::string label;
    bool enabled;
};

struct ButtonLayout {
    Button run;
    Button step;
    Button restart;
    Button menu;
    Button minus;
    Button plus;
    Button hint;
    Button choices[LevelView::MAX_CHOICES];
    int choiceCount;
    Button retry;
    Button leave;
};

static void setButton(Button& button, int x, int y, int w, int h,
                      const std::string& label, bool enabled) {
    button.x = x;
    button.y = y;
    button.w = w;
    button.h = h;
    button.label = label;
    button.enabled = enabled;
}

static bool hit(const Button& button, int px, int py) {
    return px >= button.x && px < button.x + button.w &&
           py >= button.y && py < button.y + button.h;
}

static int textWidth(const sf::Font& font, const std::string& text, int size) {
    sf::Text label(font, text, static_cast<unsigned int>(size));
    return static_cast<int>(label.getLocalBounds().size.x);
}

static void drawText(sf::RenderWindow& window, const sf::Font& font,
                     const std::string& text, int size, int x, int y,
                     int color) {
    if (text.empty()) {
        return;
    }
    sf::Text label(font, text, static_cast<unsigned int>(size));
    label.setFillColor(Theme::color(color));
    label.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
    window.draw(label);
}

static void drawCentered(sf::RenderWindow& window, const sf::Font& font,
                         const std::string& text, int size, int centerX, int y,
                         int color) {
    if (text.empty()) {
        return;
    }
    sf::Text label(font, text, static_cast<unsigned int>(size));
    const sf::FloatRect bounds = label.getLocalBounds();
    const int x = centerX - static_cast<int>(bounds.size.x / 2.0f) -
                  static_cast<int>(bounds.position.x);
    label.setFillColor(Theme::color(color));
    label.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
    window.draw(label);
}

static void drawFilledRect(sf::RenderWindow& window, int x, int y, int w, int h,
                           int color) {
    sf::RectangleShape shape(sf::Vector2f(static_cast<float>(w),
                                          static_cast<float>(h)));
    shape.setFillColor(Theme::color(color));
    shape.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
    window.draw(shape);
}

static void drawFilledRectAlpha(sf::RenderWindow& window, int x, int y,
                                int w, int h, int color, int alpha) {
    sf::RectangleShape shape(sf::Vector2f(static_cast<float>(w),
                                          static_cast<float>(h)));
    sf::Color fill = Theme::color(color);
    fill.a = static_cast<std::uint8_t>(alpha);
    shape.setFillColor(fill);
    shape.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
    window.draw(shape);
}

static void drawBorder(sf::RenderWindow& window, int x, int y, int w, int h,
                       int color) {
    drawFilledRect(window, x, y, w, 2, color);
    drawFilledRect(window, x, y + h - 2, w, 2, color);
    drawFilledRect(window, x, y, 2, h, color);
    drawFilledRect(window, x + w - 2, y, 2, h, color);
}

static void drawDashedBorder(sf::RenderWindow& window, int x, int y, int w,
                             int h, int color) {
    const int dash = 6;
    const int gap = 4;
    sf::RectangleShape piece;
    piece.setFillColor(Theme::color(color));
    for (int px = x; px < x + w; px += dash + gap) {
        int length = dash;
        if (px + length > x + w) {
            length = x + w - px;
        }
        piece.setSize(sf::Vector2f(static_cast<float>(length), 2.0f));
        piece.setPosition(sf::Vector2f(static_cast<float>(px), static_cast<float>(y)));
        window.draw(piece);
        piece.setPosition(sf::Vector2f(static_cast<float>(px),
                                       static_cast<float>(y + h - 2)));
        window.draw(piece);
    }
    for (int py = y; py < y + h; py += dash + gap) {
        int length = dash;
        if (py + length > y + h) {
            length = y + h - py;
        }
        piece.setSize(sf::Vector2f(2.0f, static_cast<float>(length)));
        piece.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(py)));
        window.draw(piece);
        piece.setPosition(sf::Vector2f(static_cast<float>(x + w - 2),
                                       static_cast<float>(py)));
        window.draw(piece);
    }
}

static void drawMeter(sf::RenderWindow& window, int x, int y, int w, int h,
                      int value, int maxValue, int fillColor) {
    drawFilledRect(window, x, y, w, h, Theme::PANEL_FILL);
    drawBorder(window, x, y, w, h, Theme::MAZE_OUTLINE);
    int blocks = maxValue;
    if (blocks > 10) {
        blocks = 10;
    }
    if (blocks <= 0) {
        return;
    }
    const int gap = 2;
    const int blockW = (w - 4 - (blocks - 1) * gap) / blocks;
    if (blockW <= 0) {
        return;
    }
    if (value < 0) {
        value = 0;
    }
    if (value > maxValue) {
        value = maxValue;
    }
    int filled = (value * blocks + maxValue - 1) / maxValue;
    if (filled > blocks) {
        filled = blocks;
    }
    const int blockH = h - 4;
    for (int i = 0; i < blocks; ++i) {
        const int bx = x + 2 + i * (blockW + gap);
        const int color = i < filled ? fillColor : Theme::PANEL_FILL;
        drawFilledRect(window, bx, y + 2, blockW, blockH, color);
    }
}

static void drawButton(sf::RenderWindow& window, const sf::Font& font,
                       const Button& button, bool hover) {
    drawFilledRect(window, button.x, button.y, button.w, button.h,
                   Theme::PANEL2_FILL);
    if (button.enabled) {
        const int outline = hover ? Theme::TEXT : Theme::ACCENT_GOLD;
        drawBorder(window, button.x, button.y, button.w, button.h, outline);
    } else {
        drawDashedBorder(window, button.x, button.y, button.w, button.h,
                         Theme::DIM_TEXT);
    }
    if (button.label.empty()) {
        return;
    }
    sf::Text label(font, button.label, static_cast<unsigned int>(Theme::MIN_READ_SIZE));
    label.setFillColor(Theme::color(button.enabled ? Theme::TEXT : Theme::DIM_TEXT));
    const sf::FloatRect bounds = label.getLocalBounds();
    const int tx = button.x + (button.w - static_cast<int>(bounds.size.x)) / 2 -
                   static_cast<int>(bounds.position.x);
    const int ty = button.y + (button.h - static_cast<int>(bounds.size.y)) / 2 -
                   static_cast<int>(bounds.position.y);
    label.setPosition(sf::Vector2f(static_cast<float>(tx), static_cast<float>(ty)));
    window.draw(label);
}

static std::string speedText(float value) {
    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "%g", static_cast<double>(value));
    return std::string(buffer);
}

static int wrapText(const sf::Font& font, const std::string& text, int size,
                    int maxWidth, std::string* lines, int maxLines) {
    int count = 0;
    int start = 0;
    const int length = static_cast<int>(text.size());
    while (start < length && count < maxLines) {
        int end = start;
        int lastSpace = -1;
        while (end < length) {
            if (text[static_cast<size_t>(end)] == ' ') {
                lastSpace = end;
            }
            const std::string candidate = text.substr(static_cast<size_t>(start),
                                                      static_cast<size_t>(end - start + 1));
            if (textWidth(font, candidate, size) > maxWidth) {
                break;
            }
            ++end;
        }
        if (end >= length) {
            lines[count] = text.substr(static_cast<size_t>(start));
            ++count;
            start = length;
            break;
        }
        int cut = lastSpace > start ? lastSpace : end;
        if (cut <= start) {
            cut = start + 1;
        }
        lines[count] = text.substr(static_cast<size_t>(start),
                                   static_cast<size_t>(cut - start));
        ++count;
        start = cut;
        while (start < length && text[static_cast<size_t>(start)] == ' ') {
            ++start;
        }
    }
    if (start < length && count > 0) {
        lines[count - 1] += "...";
    }
    return count;
}

static void buildLayout(const LevelView& view, int backTarget,
                        const sf::Font& font, ButtonLayout& out) {
    setButton(out.run, 40, 660, 76, 32, "Run", true);
    setButton(out.step, 124, 660, 76, 32, "Step", true);
    setButton(out.restart, 208, 660, 100, 32, "Restart", true);
    setButton(out.menu, 316, 660, 76, 32,
              backTarget == ScreenId::QUIT ? "Exit" : "Menu", true);
    setButton(out.minus, 400, 660, 32, 32, "-", true);
    setButton(out.plus, 552, 660, 32, 32, "+", true);
    setButton(out.hint, 40, 606, 100, 30, "Hint", true);
    out.choiceCount = view.choiceCount;
    if (out.choiceCount > LevelView::MAX_CHOICES) {
        out.choiceCount = LevelView::MAX_CHOICES;
    }
    // Size choice buttons to their labels so long verdicts do not overlap.
    const int choiceH = 32;
    const int padX = 16;
    const int gap = 12;
    const int rightLimit = Theme::WINDOW_WIDTH - 16;
    const int minW = 100;
    int rowY = 660;
    int x = 592;
    for (int i = 0; i < LevelView::MAX_CHOICES; ++i) {
        if (i >= out.choiceCount || view.choices[i].text.empty()) {
            setButton(out.choices[i], 0, 0, 0, 0, "", false);
            continue;
        }
        const int tw = textWidth(font, view.choices[i].text, Theme::MIN_READ_SIZE);
        int w = tw + padX * 2;
        if (w < minW) {
            w = minW;
        }
        if (x + w > rightLimit) {
            rowY = 620;
            x = 160;
            if (x + w > rightLimit) {
                w = rightLimit - x;
            }
        }
        setButton(out.choices[i], x, rowY, w, choiceH, view.choices[i].text,
                  view.choices[i].enabled);
        x += w + gap;
    }
    setButton(out.retry, 290, 486, 120, 32, "Retry", true);
    setButton(out.leave, 430, 486, 120, 32, "Leave", true);
}

LevelScreen::LevelScreen(const sf::Font& font, MissionSource& source)
    : fontPtr(&font), boldPtr(nullptr), missionSource(source),
      missionPtr(nullptr), controller(new AnimationController()),
      view(new LevelView()), backTarget(ScreenId::QUIT),
      nextScreenValue(ScreenId::STAY), mouseX(-1), mouseY(-1),
      sentToResult(false), animationClock() {
    view->clear();
}

LevelScreen::~LevelScreen() {
    releaseMission();
    delete controller;
    delete view;
}

void LevelScreen::setBackTarget(int screenId) {
    backTarget = screenId;
}

void LevelScreen::setBoldFont(const sf::Font& font) {
    boldPtr = &font;
}

void LevelScreen::onEnter(GameState& state) {
    releaseMission();
    nextScreenValue = ScreenId::STAY;
    mouseX = -1;
    mouseY = -1;
    sentToResult = false;
    animationClock.restart();
    view->clear();
    int act = state.currentAct;
    int level = state.currentLevel;
    if (act == 0) {
        act = 1;
        level = 1;
    }
    std::string message;
    missionPtr = missionSource.create(act, level, message);
    if (missionPtr == nullptr) {
        view->message = message.empty() ? "mission unavailable" : message;
        controller->attach(nullptr);
    } else {
        controller->attach(missionPtr);
        refreshView();
    }
}

void LevelScreen::handleEvent(const sf::Event& event, GameState& state) {
    (void)state;
    if (const auto* moved = event.getIf<sf::Event::MouseMoved>()) {
        mouseX = moved->position.x;
        mouseY = moved->position.y;
        return;
    }
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
            nextScreenValue = backTarget;
        } else if (key->code == sf::Keyboard::Key::Space) {
            controller->toggle();
        } else if (key->code == sf::Keyboard::Key::Right) {
            controller->pause();
            controller->stepOnce();
            refreshView();
        } else if (key->code == sf::Keyboard::Key::R) {
            controller->restart();
            refreshView();
        } else if (key->code == sf::Keyboard::Key::Up) {
            controller->faster();
        } else if (key->code == sf::Keyboard::Key::Down) {
            controller->slower();
        } else if (key->code == sf::Keyboard::Key::H && missionPtr != nullptr) {
            controller->pause();
            missionPtr->hint();
            refreshView();
        }
        return;
    }
    if (const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mouse->button != sf::Mouse::Button::Left) {
            return;
        }
        mouseX = mouse->position.x;
        mouseY = mouse->position.y;
        ButtonLayout layout;
        buildLayout(*view, backTarget, *fontPtr, layout);
        if (view->status != MissionStatus::PLAYING) {
            if (hit(layout.retry, mouseX, mouseY)) {
                controller->restart();
                refreshView();
            } else if (hit(layout.leave, mouseX, mouseY)) {
                nextScreenValue = backTarget;
            }
            return;
        }
        if (hit(layout.run, mouseX, mouseY)) {
            controller->toggle();
            refreshView();
            return;
        }
        if (hit(layout.step, mouseX, mouseY)) {
            controller->pause();
            controller->stepOnce();
            refreshView();
            return;
        }
        if (hit(layout.restart, mouseX, mouseY)) {
            controller->restart();
            refreshView();
            return;
        }
        if (hit(layout.menu, mouseX, mouseY)) {
            nextScreenValue = backTarget;
            return;
        }
        if (hit(layout.minus, mouseX, mouseY)) {
            controller->slower();
            return;
        }
        if (hit(layout.plus, mouseX, mouseY)) {
            controller->faster();
            return;
        }
        if (hit(layout.hint, mouseX, mouseY)) {
            controller->pause();
            if (missionPtr != nullptr) {
                missionPtr->hint();
            }
            refreshView();
            return;
        }
        for (int i = 0; i < layout.choiceCount; ++i) {
            if (layout.choices[i].enabled &&
                !layout.choices[i].label.empty() &&
                hit(layout.choices[i], mouseX, mouseY)) {
                if (missionPtr != nullptr) {
                    missionPtr->onChoice(i);
                }
                refreshView();
                return;
            }
        }
        if (missionPtr == nullptr || mouseX < 40 || mouseX > 820 ||
            mouseY < 120 || mouseY > 640) {
            return;
        }
        RenderGraph graph;
        int vertexCount = view->vertexCount;
        if (vertexCount > LevelView::MAX_V) {
            vertexCount = LevelView::MAX_V;
        }
        for (int i = 0; i < vertexCount; ++i) {
            graph.addVertex(static_cast<float>(view->vx[i]),
                            static_cast<float>(view->vy[i]),
                            view->vstate[i], i);
            graph.setLabel(i, view->vlabel[i]);
        }
        int edgeCount = view->edgeCount;
        if (edgeCount > LevelView::MAX_E) {
            edgeCount = LevelView::MAX_E;
        }
        for (int i = 0; i < edgeCount; ++i) {
            graph.addEdge(view->efrom[i], view->eto[i], view->eweight[i],
                          view->estate[i], view->edirected[i],
                          view->eoffset[i], view->eshowWeight[i]);
        }
        const int vertex = GraphRenderer::vertexAt(graph,
                                                   static_cast<float>(mouseX),
                                                   static_cast<float>(mouseY));
        if (vertex >= 0) {
            missionPtr->onVertexClick(vertex);
            refreshView();
            return;
        }
        const int edge = GraphRenderer::edgeAt(graph,
                                               static_cast<float>(mouseX),
                                               static_cast<float>(mouseY));
        if (edge >= 0) {
            missionPtr->onEdgeClick(edge);
            refreshView();
        }
    }
}

void LevelScreen::update(float dt, GameState& state) {
    controller->update(dt);
    refreshView();
    if (!sentToResult && view->status != MissionStatus::PLAYING &&
        missionPtr != nullptr) {
        state.lastResult = *view;
        state.hasResult = true;
        const int index =
            GameState::campaignIndex(state.currentAct, state.currentLevel);
        state.recordStars(index, view->stars);
        std::string saveMessage;
        ProgressSave::save(state.starsByLevel, saveMessage);
        nextScreenValue = ScreenId::RESULT;
        sentToResult = true;
    }
}

void LevelScreen::draw(sf::RenderWindow& window, const GameState& state) {
    (void)state;
    refreshView();
    window.clear(Theme::color(Theme::BACKGROUND));
    const float elapsed = animationClock.getElapsedTime().asSeconds();
    BackgroundScene::draw(window, elapsed, Theme::WINDOW_WIDTH,
                          Theme::WINDOW_HEIGHT, 1);
    drawTop(window, *view);
    drawCanvas(window, *view);
    drawPanel(window, *view);
    drawBottom(window, *view);
    if (view->status != MissionStatus::PLAYING) {
        drawOverlay(window, *view);
    }
}

int LevelScreen::nextScreen() const {
    return nextScreenValue;
}

void LevelScreen::releaseMission() {
    if (missionPtr != nullptr) {
        missionSource.release(missionPtr);
        missionPtr = nullptr;
    }
    controller->attach(nullptr);
}

void LevelScreen::refreshView() {
    if (missionPtr != nullptr) {
        missionPtr->view(*view);
    }
}

void LevelScreen::drawTop(sf::RenderWindow& window, const LevelView& view) const {
    drawFilledRectAlpha(window, 0, 0, Theme::WINDOW_WIDTH, 80,
                        Theme::BACKGROUND, Theme::STRIP_ALPHA);
    drawText(window, activeFont(), view.title, Theme::FONT_HEADING, 40, 8,
             Theme::ACCENT_GOLD);
    std::string lines[2];
    const int lineCount = wrapText(*fontPtr, view.objective,
                                   Theme::MIN_READ_SIZE, 1200, lines, 2);
    for (int i = 0; i < lineCount; ++i) {
        drawText(window, *fontPtr, lines[i], Theme::MIN_READ_SIZE, 40,
                 38 + i * 20, Theme::TEXT);
    }
    if (!view.message.empty()) {
        drawText(window, *fontPtr, view.message, Theme::MIN_READ_SIZE, 40, 86,
                 Theme::TEXT);
    }
    const int labelY = 78;
    const int barY = 98;
    const std::string mistakes = "MISTAKES " + std::to_string(view.mistakes) +
                                 "/" + std::to_string(view.mistakeBudget);
    if (view.capacity > 0) {
        const std::string heat = "HEAT " + std::to_string(view.heat) +
                                 "/" + std::to_string(view.capacity);
        drawText(window, *fontPtr, heat, Theme::MIN_READ_SIZE, 860, labelY,
                 Theme::TEXT);
        drawMeter(window, 860, barY, 180, 10, view.heat, view.capacity,
                  Theme::ACCENT_ORANGE);
        drawText(window, *fontPtr, mistakes, Theme::MIN_READ_SIZE, 1060,
                 labelY, Theme::TEXT);
        drawMeter(window, 1060, barY, 180, 10, view.mistakes,
                  view.mistakeBudget, Theme::ACCENT_ORANGE);
    } else {
        drawText(window, *fontPtr, mistakes, Theme::MIN_READ_SIZE, 860, labelY,
                 Theme::TEXT);
        drawMeter(window, 860, barY, 180, 10, view.mistakes,
                  view.mistakeBudget, Theme::ACCENT_ORANGE);
    }
}

void LevelScreen::drawCanvas(sf::RenderWindow& window,
                             const LevelView& view) const {
    RenderGraph graph;
    int vertexCount = view.vertexCount;
    if (vertexCount > LevelView::MAX_V) {
        vertexCount = LevelView::MAX_V;
    }
    for (int i = 0; i < vertexCount; ++i) {
        graph.addVertex(static_cast<float>(view.vx[i]),
                        static_cast<float>(view.vy[i]), view.vstate[i], i);
        graph.setLabel(i, view.vlabel[i]);
    }
    int edgeCount = view.edgeCount;
    if (edgeCount > LevelView::MAX_E) {
        edgeCount = LevelView::MAX_E;
    }
    for (int i = 0; i < edgeCount; ++i) {
        graph.addEdge(view.efrom[i], view.eto[i], view.eweight[i],
                      view.estate[i], view.edirected[i], view.eoffset[i],
                      view.eshowWeight[i]);
    }
    drawFilledRect(window, 40, 120, 780, 520, Theme::CANVAS_FILL);
    sf::VertexArray grid(sf::PrimitiveType::Triangles);
    for (int x = 60; x <= 800; x += 40) {
        for (int y = 140; y <= 620; y += 40) {
            PixelSprite::quad(grid, static_cast<float>(x),
                              static_cast<float>(y),
                              static_cast<float>(x + 2),
                              static_cast<float>(y + 2),
                              Theme::color(Theme::CANVAS_GRID));
        }
    }
    window.draw(grid);
    const float elapsed = animationClock.getElapsedTime().asSeconds();
    int phase = static_cast<int>(elapsed * 8.0f) % 6;
    const int frames[6] = {0, 1, 2, 3, 2, 1};
    GraphRenderer::draw(window, *fontPtr, graph, frames[phase],
                        SpriteArt::RIGHT);
    drawBorder(window, 40, 120, 780, 520, Theme::MAZE_OUTLINE);
}

void LevelScreen::drawPanel(sf::RenderWindow& window,
                            const LevelView& view) const {
    drawFilledRect(window, 840, 120, 420, 520, Theme::PANEL2_FILL);
    drawBorder(window, 840, 120, 420, 520, Theme::ACCENT_MAGENTA);
    const int left = 848;
    const int width = 404;
    const int textWidthMax = width - 8;
    const int contentBottom = 628;
    const int barColors[4] = {
        Theme::ACCENT_TEAL, Theme::ACCENT_MAGENTA,
        Theme::ACCENT_ORANGE, Theme::ACCENT_PURPLE
    };
    int y = 128;
    bool full = false;
    int sectionCount = view.sectionCount;
    if (sectionCount > LevelView::MAX_SECTIONS) {
        sectionCount = LevelView::MAX_SECTIONS;
    }
    for (int s = 0; s < sectionCount && !full; ++s) {
        if (y + 24 > contentBottom) {
            if (y + 16 <= contentBottom) {
                drawText(window, *fontPtr, "...", Theme::MIN_READ_SIZE, left, y,
                         Theme::DIM_TEXT);
            }
            full = true;
            break;
        }
        drawFilledRect(window, left, y, width, 24, barColors[s % 4]);
        drawText(window, activeFont(), view.sections[s].title,
                 Theme::MIN_READ_SIZE, left + 4, y + 4, Theme::BACKGROUND);
        y += 28;
        int lineCount = view.sections[s].lineCount;
        if (lineCount > PanelSection::MAX_LINES) {
            lineCount = PanelSection::MAX_LINES;
        }
        for (int i = 0; i < lineCount && !full; ++i) {
            std::string line = view.sections[s].lines[i];
            const bool highlight = i == view.sections[s].highlightLine;
            if (highlight) {
                line = "> " + line;
            } else {
                line = "  " + line;
            }
            std::string parts[6];
            const int partCount =
                wrapText(*fontPtr, line, Theme::MIN_READ_SIZE, textWidthMax,
                         parts, 6);
            for (int p = 0; p < partCount; ++p) {
                if (y + 16 > contentBottom) {
                    full = true;
                    break;
                }
                const bool lastPart = (p + 1 >= partCount) &&
                                      (i + 1 >= lineCount) &&
                                      (s + 1 >= sectionCount);
                if (!lastPart && y + 36 > contentBottom) {
                    drawText(window, *fontPtr, "...", Theme::MIN_READ_SIZE,
                             left, y, Theme::DIM_TEXT);
                    full = true;
                    break;
                }
                drawText(window, *fontPtr, parts[p], Theme::MIN_READ_SIZE,
                         left, y, highlight ? Theme::TEXT : Theme::DIM_TEXT);
                y += 20;
            }
        }
        if (!full) {
            y += 6;
        }
    }
}

void LevelScreen::drawBottom(sf::RenderWindow& window,
                             const LevelView& view) const {
    drawFilledRectAlpha(window, 0, 650, Theme::WINDOW_WIDTH, 70,
                        Theme::BACKGROUND, Theme::STRIP_ALPHA);
    drawBorder(window, 0, 650, Theme::WINDOW_WIDTH, 70,
               Theme::MAZE_OUTLINE);
    ButtonLayout layout;
    buildLayout(view, backTarget, *fontPtr, layout);
    drawButton(window, *fontPtr, layout.run, hit(layout.run, mouseX, mouseY));
    drawButton(window, *fontPtr, layout.step, hit(layout.step, mouseX, mouseY));
    drawButton(window, *fontPtr, layout.restart,
               hit(layout.restart, mouseX, mouseY));
    drawButton(window, *fontPtr, layout.menu, hit(layout.menu, mouseX, mouseY));
    drawButton(window, *fontPtr, layout.minus,
               hit(layout.minus, mouseX, mouseY));
    drawButton(window, *fontPtr, layout.plus, hit(layout.plus, mouseX, mouseY));
    drawButton(window, *fontPtr, layout.hint, hit(layout.hint, mouseX, mouseY));
    drawText(window, *fontPtr, "SPEED " + speedText(controller->speed()),
             Theme::MIN_READ_SIZE, 440, 668, Theme::TEXT);
    for (int i = 0; i < layout.choiceCount; ++i) {
        if (layout.choices[i].label.empty()) {
            continue;
        }
        drawButton(window, *fontPtr, layout.choices[i],
                   hit(layout.choices[i], mouseX, mouseY));
    }
}

void LevelScreen::drawOverlay(sf::RenderWindow& window,
                              const LevelView& view) const {
    drawFilledRect(window, 150, 230, 560, 300, Theme::PANEL2_FILL);
    drawBorder(window, 150, 230, 560, 300, Theme::ACCENT_GOLD);
    const std::string banner = view.status == MissionStatus::SUCCESS
                                   ? "MISSION COMPLETE"
                                   : "MISSION FAILED";
    drawCentered(window, activeFont(), banner, Theme::FONT_HEADING, 430, 248,
                 Theme::TEXT);
    const char* const filledRows[5] = {
        "..#..", ".###.", "#####", ".###.", "..#.."
    };
    const char* const emptyRows[5] = {
        "..#..", ".#.#.", "#...#", ".#.#.", "..#.."
    };
    SpritePalette palette;
    sf::VertexArray stars(sf::PrimitiveType::Triangles);
    const int starScale = Theme::SPRITE_SCALE * 2;
    for (int i = 0; i < 3; ++i) {
        const bool filled = i < view.stars;
        const char* const* rows = filled ? filledRows : emptyRows;
        palette.set('#', Theme::color(filled ? Theme::TEXT : Theme::DIM_TEXT));
        PixelSprite::append(stars, rows, 5, palette,
                            static_cast<float>(350 + i * 60), 286.0f,
                            starScale);
    }
    window.draw(stars);
    drawCentered(window, *fontPtr,
                 "MISTAKES " + std::to_string(view.mistakes) + "/" +
                     std::to_string(view.mistakeBudget),
                 Theme::MIN_READ_SIZE, 430, 336, Theme::TEXT);
    int y = 360;
    if (view.capacity > 0) {
        drawCentered(window, *fontPtr,
                     "HEAT " + std::to_string(view.heat) + "/" +
                         std::to_string(view.capacity),
                     Theme::MIN_READ_SIZE, 430, y, Theme::TEXT);
        y += 20;
    }
    drawCentered(window, *fontPtr, "ANSWER: " + view.referenceAnswer,
                 Theme::MIN_READ_SIZE, 430, y, Theme::TEXT);
    y += 24;
    std::string lines[3];
    const int lineCount = wrapText(*fontPtr, view.explanation,
                                   Theme::MIN_READ_SIZE, 520, lines, 3);
    for (int i = 0; i < lineCount; ++i) {
        drawText(window, *fontPtr, lines[i], Theme::MIN_READ_SIZE, 180,
                 y + i * 20, Theme::DIM_TEXT);
    }
    ButtonLayout layout;
    buildLayout(view, backTarget, *fontPtr, layout);
    drawButton(window, *fontPtr, layout.retry,
               hit(layout.retry, mouseX, mouseY));
    drawButton(window, *fontPtr, layout.leave,
               hit(layout.leave, mouseX, mouseY));
}

const sf::Font& LevelScreen::activeFont() const {
    return boldPtr != nullptr ? *boldPtr : *fontPtr;
}
