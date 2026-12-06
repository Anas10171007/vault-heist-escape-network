#include "gui/core/SpriteArt.h"

#include "gui/core/Theme.h"

#include <SFML/Graphics.hpp>

#include <iostream>

struct Gallery {

    static constexpr const char* const LABELS[5] = {
        "STATES", "COLOUR OFF", "FRAMES", "DIRS", "ANIM"
    };
    static constexpr int FRAMES[6] = {0, 1, 2, 3, 2, 1};
    static constexpr int FRAME_COUNT = 6;
    static constexpr int CHOMPER_FRAMES = 4;
    static constexpr float FPS = 8.0f;

    static void label(sf::RenderWindow& window, const sf::Font& font,
                      const char* text, int x, int y) {
        sf::Text line(font, text, Theme::FONT_PANEL_BODY);
        line.setFillColor(Theme::color(Theme::TEXT));
        line.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
        window.draw(line);
    }

    static void drawBody(sf::VertexArray& va, int state, sf::Color body,
                         int x, int y, int scale) {
        if (state == 1) {
            SpriteArt::appendChomper(va, 0, SpriteArt::RIGHT, body,
                                     static_cast<float>(x), static_cast<float>(y), scale);
        } else {
            SpriteArt::appendSpook(va, state, body,
                                   static_cast<float>(x), static_cast<float>(y), scale);
        }
    }
};

int main() {
    sf::Font font;
    if (!font.openFromFile(Theme::FONT_REGULAR)) {
        std::cout << "Cannot load " << Theme::FONT_REGULAR << '\n';
        return 1;
    }
    font.setSmooth(false);

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Escape Network");
    sf::Clock clock;
    const int scale = 6;
    const int spritePx = Theme::SPRITE_GRID * scale;
    const int margin = Theme::FONT_PANEL_BODY;
    const int labelWidth = Theme::FONT_SCREEN_TITLE * 6;
    const int firstX = margin + labelWidth;
    const int step = spritePx + margin;
    const int rowStep = spritePx + Theme::FONT_HEADING;

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }
        }

        window.clear(Theme::color(Theme::BACKGROUND));

        const int rowA = margin;
        Gallery::label(window, font, Gallery::LABELS[0], margin, rowA);
        for (int state = 0; state < Theme::STATE_COUNT; ++state) {
            const int x = firstX + state * step;
            sf::VertexArray sprite(sf::PrimitiveType::Triangles);
            SpriteArt::appendVertex(sprite, state, static_cast<float>(x),
                                    static_cast<float>(rowA), scale, 0, SpriteArt::RIGHT);
            window.draw(sprite);
            const char* tag = Theme::stateTag(state);
            char text[8];
            text[0] = tag[0] != '\0' ? tag[0] : '-';
            text[1] = ' ';
            text[2] = '0';
            text[3] = static_cast<char>('0' + state);
            text[4] = '\0';
            Gallery::label(window, font, text, x, rowA + spritePx);
        }

        const int rowB = rowA + rowStep;
        Gallery::label(window, font, Gallery::LABELS[1], margin, rowB);
        for (int state = 0; state < Theme::STATE_COUNT; ++state) {
            const int x = firstX + state * step;
            sf::VertexArray sprite(sf::PrimitiveType::Triangles);
            Gallery::drawBody(sprite, state, Theme::stateColor(0), x, rowB, scale);
            window.draw(sprite);
        }

        const int rowC = rowB + rowStep;
        Gallery::label(window, font, Gallery::LABELS[2], margin, rowC);
        for (int frame = 0; frame < Gallery::CHOMPER_FRAMES; ++frame) {
            const int x = firstX + frame * step;
            sf::VertexArray sprite(sf::PrimitiveType::Triangles);
            SpriteArt::appendChomper(sprite, frame, SpriteArt::RIGHT,
                                     Theme::stateColor(1), static_cast<float>(x),
                                     static_cast<float>(rowC), scale);
            window.draw(sprite);
        }

        const int rowD = rowC + rowStep;
        Gallery::label(window, font, Gallery::LABELS[3], margin, rowD);
        const int dirs[4] = {SpriteArt::RIGHT, SpriteArt::DOWN,
                             SpriteArt::LEFT, SpriteArt::UP};
        for (int i = 0; i < 4; ++i) {
            const int x = firstX + i * step;
            sf::VertexArray sprite(sf::PrimitiveType::Triangles);
            SpriteArt::appendChomper(sprite, 2, dirs[i], Theme::stateColor(1),
                                     static_cast<float>(x), static_cast<float>(rowD), scale);
            window.draw(sprite);
        }

        const int rowE = rowD + rowStep;
        Gallery::label(window, font, Gallery::LABELS[4], margin, rowE);
        const int tick = static_cast<int>(clock.getElapsedTime().asSeconds() * Gallery::FPS);
        const int frame = Gallery::FRAMES[tick % Gallery::FRAME_COUNT];
        sf::VertexArray animated(sf::PrimitiveType::Triangles);
        SpriteArt::appendChomper(animated, frame, SpriteArt::RIGHT,
                                 Theme::stateColor(1), static_cast<float>(firstX),
                                 static_cast<float>(rowE), scale);
        window.draw(animated);

        window.display();
    }

    return 0;
}
