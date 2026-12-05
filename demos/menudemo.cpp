#include "gui/core/Theme.h"
#include "gui/screens/MenuScreen.h"

#include <SFML/Graphics.hpp>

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
            std::cout << "next: " << screenName(next) << '\n';
            if (next == ScreenId::QUIT) {
                window.close();
                break;
            }
            screen.onEnter(state);
        }

        // draw() already fills the background through drawBackground.
        screen.draw(window, state);
        window.display();
    }
    return 0;
}
