#include "gui/core/Theme.h"
#include "gui/screens/InstructionsScreen.h"

#include <SFML/Graphics.hpp>

#include <iostream>

int main() {
    InstructionsScreen screen;
    GameState state;

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Instructions");
    screen.onEnter(state);

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                continue;
            }
            screen.handleEvent(*event, state);
        }

        if (screen.nextScreen() == ScreenId::MENU) {
            std::cout << "next: menu\n";
            window.close();
            break;
        }

        screen.draw(window, state);
        window.display();
    }
    return 0;
}
