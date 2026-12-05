#include "gui/core/Theme.h"
#include "gui/screens/MapScreen.h"

#include <SFML/Graphics.hpp>

#include <iostream>

static void unlockDemo(GameState& state) {
    // Level 1.1 done with 3 stars, 1.2 with 1 star, 2.1 unlocked empty.
    state.recordStars(0, 3);
    state.recordStars(1, 1);
    state.currentAct = 2;
    state.currentLevel = 1;
}

static const char* screenName(int id) {
    if (id == ScreenId::LEVEL) {
        return "level";
    }
    if (id == ScreenId::MENU) {
        return "menu";
    }
    return "stay";
}

int main() {
    MapScreen screen;
    GameState state;
    unlockDemo(state);

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Map");
    screen.onEnter(state);

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                continue;
            }
            screen.handleEvent(*event, state);
        }

        const int next = screen.nextScreen();
        if (next != ScreenId::STAY) {
            std::cout << "next: " << screenName(next)
                      << " act " << state.currentAct
                      << " level " << state.currentLevel << '\n';
            if (next == ScreenId::MENU || next == ScreenId::LEVEL) {
                window.close();
                break;
            }
            screen.onEnter(state);
        }

        screen.draw(window, state);
        window.display();
    }
    return 0;
}
