#include "gui/core/BackgroundScene.h"

#include "gui/core/Theme.h"

#include <SFML/Graphics.hpp>

#include <iomanip>
#include <iostream>

struct Demo
{
    static constexpr int LABEL_COUNT = 3;
    static constexpr const char* LABELS[LABEL_COUNT] = {
        "SPACE: FREEZE TIME",
        "D: DIM 0/1",
        "ESCAPE: EXIT"
    };

    static void drawText(sf::RenderWindow& window, const sf::Font& font,
                         const char* text, int size, int x, int y, int color) {
        sf::Text label(font, text, static_cast<unsigned int>(size));
        label.setFillColor(Theme::color(color));
        label.setPosition(sf::Vector2f(static_cast<float>(x),
                                       static_cast<float>(y)));
        window.draw(label);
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
    float timeSeconds = 0.0f;
    float totalFrameSeconds = 0.0f;
    int frameCount = 0;
    bool frozen = false;
    bool reported = false;
    int dim = 0;

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else if (key->code == sf::Keyboard::Key::Space) {
                    frozen = !frozen;
                } else if (key->code == sf::Keyboard::Key::D) {
                    dim = dim == 0 ? 1 : 0;
                }
            }
        }

        const float dt = clock.restart().asSeconds();
        if (!frozen) {
            timeSeconds += dt;
        }
        totalFrameSeconds += dt;
        ++frameCount;
        if (!reported && frameCount >= 300) {
            const float average = totalFrameSeconds * 1000.0f /
                                  static_cast<float>(frameCount);
            std::cout << "average frame time over 300 frames ms: "
                      << std::fixed << std::setprecision(2) << average
                      << std::endl;
            reported = true;
        }

        window.clear(Theme::color(Theme::BACKGROUND));
        BackgroundScene::draw(window, timeSeconds, Theme::WINDOW_WIDTH,
                              Theme::WINDOW_HEIGHT, dim);
        Demo::drawText(window, font, "ESCAPE NETWORK", Theme::FONT_MENU_TITLE,
                       40, 40, Theme::ACCENT_GOLD);
        for (int i = 0; i < Demo::LABEL_COUNT; ++i) {
            Demo::drawText(window, font, Demo::LABELS[i],
                           Theme::FONT_HEADING, 40, 120 + i * 40,
                           Theme::TEXT);
        }
        window.display();
    }

    return 0;
}
