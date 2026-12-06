#include "gui/core/Theme.h"
#include "gui/screens/MenuScreen.h"

#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>

#include <iostream>

static const char* screenName(int id) {
    if (id == ScreenId::MAP) {
        return "map";
    }
    if (id == ScreenId::INSTRUCTIONS) {
        return "instructions";
    }
    if (id == ScreenId::QUIT) {
        return "quit";
    }
    return "stay";
}

int main() {
    MenuScreen screen;
    GameState state;

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Menu");
    screen.onEnter(state);
    sf::Clock clock;

    while (window.isOpen()) {
        const float dt = clock.restart().asSeconds();
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                continue;
            }
            screen.handleEvent(*event, state);
        }

        screen.update(dt, state);

        const int next = screen.nextScreen();
        if (next != ScreenId::STAY) {
            std::cout << "next: " << screenName(next) << '\n';
            if (next == ScreenId::QUIT) {
                window.close();
                break;
            }
            screen.onEnter(state);
        }

        // draw() fills Look v2 through drawBackground.
        screen.draw(window, state);
        window.display();
    }
    return 0;
}
