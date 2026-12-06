#include "gui/core/Theme.h"
#include "gui/widgets/StatePanel.h"

#include <SFML/Graphics.hpp>

#include <iostream>

static void fillSample(LevelView& view) {
    view.clear();
    view.sectionCount = 2;

    view.sections[0].title = "Queue";
    view.sections[0].lineCount = 4;
    view.sections[0].lines[0] = "front: 0";
    view.sections[0].lines[1] = "1";
    view.sections[0].lines[2] = "4";
    view.sections[0].lines[3] = "back: 2";
    view.sections[0].highlightLine = 0;

    view.sections[1].title = "Distance";
    view.sections[1].lineCount = 4;
    view.sections[1].lines[0] = "0: 0";
    view.sections[1].lines[1] = "1: 2";
    view.sections[1].lines[2] = "2: 5";
    view.sections[1].lines[3] = "3: INF";
    view.sections[1].highlightLine = 2;
}

static void fillOverflow(LevelView& view) {
    view.clear();
    view.sectionCount = 1;
    view.sections[0].title = "A long title that cannot fit in this narrow panel";
    view.sections[0].lineCount = 12;
    view.sections[0].highlightLine = 1;
    for (int i = 0; i < view.sections[0].lineCount; ++i) {
        view.sections[0].lines[i] = "line ";
        view.sections[0].lines[i].push_back(static_cast<char>('0' + (i % 10)));
    }
    view.sections[0].lines[1] = "chosen row, brighter, with a mark";
}

int main() {
    sf::Font font;
    if (!font.openFromFile(Theme::FONT_REGULAR)) {
        std::cout << "Cannot load " << Theme::FONT_REGULAR << '\n';
        return 1;
    }
    font.setSmooth(false);

    LevelView sample;
    LevelView overflow;
    fillSample(sample);
    fillOverflow(overflow);

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "State panel");
    const int margin = Theme::FONT_SCREEN_TITLE;
    const float wideW = static_cast<float>(Theme::WINDOW_WIDTH / 2 - margin * 2);
    const float tallH = static_cast<float>(Theme::WINDOW_HEIGHT - margin * 2);
    const float narrowX = static_cast<float>(Theme::WINDOW_WIDTH / 2);
    const float narrowW = static_cast<float>(Theme::WINDOW_WIDTH / 2 - margin);
    const float shortH = static_cast<float>(Theme::FONT_HEADING * 6);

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
        StatePanel::draw(window, font, sample,
                         static_cast<float>(margin), static_cast<float>(margin),
                         wideW, tallH);
        StatePanel::draw(window, font, overflow,
                         narrowX, static_cast<float>(margin),
                         narrowW, shortH);
        window.display();
    }

    return 0;
}
