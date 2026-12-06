#include "gui/core/Theme.h"
#include "gui/screens/ResultScreen.h"

#include <SFML/Graphics.hpp>

#include <iostream>

static void fillSuccess(GameState& state) {
    state.currentAct = 2;
    state.currentLevel = 1;
    state.hasResult = true;
    state.lastResult.clear();
    state.lastResult.status = MissionStatus::SUCCESS;
    state.lastResult.stars = 2;
    state.lastResult.heat = 6;
    state.lastResult.capacity = 8;
    state.lastResult.mistakes = 0;
    state.lastResult.mistakeBudget = 0;
    state.lastResult.referenceAnswer = "Path: 0 2 4";
    state.lastResult.explanation = "Shortest path cost is 6.";
}

static const char* screenName(int id) {
    if (id == ScreenId::LEVEL) {
        return "level";
    }
    if (id == ScreenId::MAP) {
        return "map";
    }
    if (id == ScreenId::MENU) {
        return "menu";
    }
    return "stay";
}

int main() {
    ResultScreen screen;
    GameState state;
    fillSuccess(state);

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Result");
    screen.onEnter(state);

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                    continue;
                }
                if (key->code == sf::Keyboard::Key::F) {
                    if (state.lastResult.status == MissionStatus::SUCCESS) {
                        state.lastResult.status = MissionStatus::FAILED;
                        state.lastResult.stars = 0;
                    } else {
                        state.lastResult.status = MissionStatus::SUCCESS;
                        state.lastResult.stars = 2;
                    }
                }
            }
            if (window.isOpen()) {
                screen.handleEvent(*event, state);
            }
        }

        const int next = screen.nextScreen();
        if (next != ScreenId::STAY) {
            std::cout << "next: " << screenName(next)
                      << " act " << state.currentAct
                      << " level " << state.currentLevel << '\n';
            screen.onEnter(state);
        }

        window.clear(Theme::color(Theme::BACKGROUND));
        screen.draw(window, state);
        window.display();
    }
    return 0;
}
