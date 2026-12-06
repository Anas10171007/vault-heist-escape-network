#include "gui/core/EdgeArt.h"

#include "gui/core/SpriteArt.h"

#include "gui/core/Theme.h"

#include <SFML/Graphics.hpp>

#include <iostream>

struct Demo {

    static constexpr int STATES[6] = {0, 1, 2, 3, 4, 5};
    static constexpr const char* LABELS[6] = {
        "UNUSED", "CURRENT", "CANDIDATE", "VISITED", "ACCEPTED", "REJECTED"
    };
    static constexpr float COS[6] = {
        1.0f, 0.7071068f, 0.0f, -0.7071068f, -1.0f, 0.0f
    };
    static constexpr float SIN[6] = {
        0.0f, 0.7071068f, 1.0f, 0.7071068f, 0.0f, -1.0f
    };
    static constexpr int ANGLES = 6;
    static constexpr float FAN_LENGTH = 200.0f;
    static constexpr float TRIM = 40.0f;
    static constexpr float HALF = Theme::SPRITE_SIZE / 2.0f;
    static constexpr int SCALE = 4;

    static void labelText(sf::RenderWindow& window, const sf::Font& font,
                          const char* text, int x, int y) {
        sf::Text line(font, text, Theme::MIN_READ_SIZE);
        line.setFillColor(Theme::color(Theme::TEXT));
        line.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
        window.draw(line);
    }

    static void vertexAt(sf::RenderWindow& window, int state, float x, float y) {
        sf::VertexArray sprite(sf::PrimitiveType::Triangles);
        SpriteArt::appendVertex(sprite, state, x - HALF, y - HALF,
                                SCALE, 0, SpriteArt::RIGHT);
        window.draw(sprite);
    }

    static void pair(sf::RenderWindow& window, const sf::Font& font,
                     float x1, float y1, float x2, float y2,
                     int state, bool directed, int offset, int weight) {
        sf::VertexArray edge(sf::PrimitiveType::Triangles);
        EdgeArt::appendEdge(edge, x1, y1, x2, y2, state, directed, offset, TRIM);
        window.draw(edge);
        vertexAt(window, state, x1, y1);
        vertexAt(window, state, x2, y2);
        const sf::Vector2f mid = EdgeArt::midpoint(x1, y1, x2, y2, offset);
        EdgeArt::drawWeight(window, font, mid.x, mid.y, weight, state);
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

        for (int i = 0; i < 6; ++i) {
            const int state = Demo::STATES[i];
            const float y = 56.0f + static_cast<float>(i * 60);
            const int labelY = static_cast<int>(y) - 8;
            Demo::labelText(window, font, Demo::LABELS[i], 10, labelY);
            Demo::pair(window, font, 170.0f, y, 470.0f, y, state, false, 0, i + 1);
            Demo::labelText(window, font, Demo::LABELS[i], 600, labelY);
            Demo::pair(window, font, 770.0f, y, 1070.0f, y, state, true, 0, i + 1);
        }

        Demo::labelText(window, font, "ANTIPARALLEL", 10, 462);
        const float ay = 510.0f;
        sf::VertexArray e1(sf::PrimitiveType::Triangles);
        sf::VertexArray e2(sf::PrimitiveType::Triangles);
        EdgeArt::appendEdge(e1, 170.0f, ay, 470.0f, ay, 0, true, 1, Demo::TRIM);
        EdgeArt::appendEdge(e2, 170.0f, ay, 470.0f, ay, 0, true, -1, Demo::TRIM);
        window.draw(e1);
        window.draw(e2);
        Demo::vertexAt(window, 0, 170.0f, ay);
        Demo::vertexAt(window, 0, 470.0f, ay);
        const sf::Vector2f m1 = EdgeArt::midpoint(170.0f, ay, 470.0f, ay, 1);
        const sf::Vector2f m2 = EdgeArt::midpoint(170.0f, ay, 470.0f, ay, -1);
        EdgeArt::drawWeight(window, font, m1.x, m1.y, 3, 0);
        EdgeArt::drawWeight(window, font, m2.x, m2.y, 7, 0);

        Demo::labelText(window, font, "FAN", 600, 470);
        const float fx = 880.0f;
        const float fy = 480.0f;
        Demo::vertexAt(window, Theme::ACCEPTED, fx, fy);
        for (int i = 0; i < Demo::ANGLES; ++i) {
            const float ex = fx + Demo::COS[i] * Demo::FAN_LENGTH;
            const float ey = fy + Demo::SIN[i] * Demo::FAN_LENGTH;
            sf::VertexArray edge(sf::PrimitiveType::Triangles);
            EdgeArt::appendEdge(edge, fx, fy, ex, ey, Theme::ACCEPTED,
                                true, 0, Demo::TRIM);
            window.draw(edge);
            Demo::vertexAt(window, Theme::ACCEPTED, ex, ey);
            const sf::Vector2f fm = EdgeArt::midpoint(fx, fy, ex, ey, 0);
            EdgeArt::drawWeight(window, font, fm.x, fm.y, i + 1, Theme::ACCEPTED);
        }

        window.display();
    }

    return 0;
}
