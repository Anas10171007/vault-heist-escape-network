#include "gui/core/PixelSprite.h"

#include "gui/core/Theme.h"

#include <SFML/Graphics.hpp>

#include <iostream>

struct TestSpook {

    static constexpr int SIZE = 12;
    static constexpr const char* const rows[SIZE] = {
        "...BBBBBB...",
        "..BBBBBBBB..",
        ".BBBBBBBBBB.",
        ".BBBBBBBBBB.",
        ".BBWWBBWWBB.",
        ".BBWKBBWKBB.",
        ".BBBBBBBBBB.",
        ".BBBBBBBBBB.",
        ".BBBBBBBBBB.",
        ".BBBBBBBBBB.",
        ".BBB.BB.BBB.",
        ".B...BB...B."
    };
};

struct SpriteDemo {

    static void make(sf::VertexArray& va, int body, int x, int y, int scale) {
        SpritePalette pal;
        pal.set('B', Theme::stateColor(body));
        pal.set('W', Theme::color(Theme::TEXT));
        pal.set('K', Theme::color(Theme::BACKGROUND));
        PixelSprite::append(va, TestSpook::rows, TestSpook::SIZE, pal,
                            static_cast<float>(x), static_cast<float>(y), scale);
    }

    static void label(sf::RenderWindow& window, const sf::Font& font,
                      const char* text, int x, int y) {
        sf::Text line(font, text, Theme::FONT_PANEL_BODY);
        line.setFillColor(Theme::color(Theme::TEXT));
        line.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
        window.draw(line);
    }
};

int main() {
    sf::Font font;
    if (!font.openFromFile(Theme::FONT_REGULAR)) {
        std::cout << "Cannot load " << Theme::FONT_REGULAR << '\n';
        return 1;
    }
    font.setSmooth(false);

    sf::VertexArray probe(sf::PrimitiveType::Triangles);
    SpriteDemo::make(probe, Theme::NORMAL, 0, 0, 4);
    std::cout << "sprite vertices (scale 4)=" << probe.getVertexCount() << '\n';

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Escape Network");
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

        const int margin = Theme::FONT_PANEL_BODY;
        const int step = Theme::SPRITE_SIZE + margin;
        const int top = margin;
        int x = margin;
        for (int state = 0; state < Theme::STATE_COUNT; ++state) {
            sf::VertexArray sprite(sf::PrimitiveType::Triangles);
            SpriteDemo::make(sprite, state, x, top, 4);
            window.draw(sprite);
            const char* tag = Theme::stateTag(state);
            char text[8];
            text[0] = tag[0] != '\0' ? tag[0] : '-';
            text[1] = ' ';
            text[2] = '0';
            text[3] = static_cast<char>('0' + state);
            text[4] = '\0';
            SpriteDemo::label(window, font, text, x, top + Theme::SPRITE_SIZE);
            x += step;
        }

        const int lower = top + Theme::SPRITE_SIZE + Theme::FONT_PANEL_BODY + Theme::FONT_HEADING;
        const int scales[3] = {2, 4, 6};
        x = margin;
        for (int i = 0; i < 3; ++i) {
            sf::VertexArray sprite(sf::PrimitiveType::Triangles);
            SpriteDemo::make(sprite, Theme::NORMAL, x, lower, scales[i]);
            window.draw(sprite);
            x += step;
        }

        window.display();
    }

    return 0;
}
