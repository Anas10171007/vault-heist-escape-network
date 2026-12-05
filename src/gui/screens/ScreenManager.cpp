#include "gui/screens/ScreenManager.h"

#include "gui/core/Theme.h"

#include <SFML/System/Clock.hpp>
#include <SFML/System/Sleep.hpp>
#include <SFML/System/Time.hpp>

ScreenManager::ScreenManager()
    : screens{}, gameState(), current(ScreenId::MENU) {
}

void ScreenManager::setScreen(int id, Screen* screen) {
    if (id < 0 || id >= ScreenId::COUNT) {
        return;
    }
    screens[id] = screen;
}

void ScreenManager::setCurrent(int id) {
    if (id < 0 || id >= ScreenId::COUNT) {
        return;
    }
    current = id;
}

void ScreenManager::run(sf::RenderWindow& window) {
    sf::Clock clock;
    const sf::Time frameTime = sf::seconds(1.0f / 60.0f);
    if (current >= 0 && current < ScreenId::COUNT && screens[current] != nullptr) {
        screens[current]->onEnter(gameState);
    }
    while (window.isOpen()) {
        const float dt = clock.restart().asSeconds();
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                break;
            }
            if (current >= 0 && current < ScreenId::COUNT &&
                screens[current] != nullptr) {
                screens[current]->handleEvent(*event, gameState);
            }
        }
        if (!window.isOpen()) {
            break;
        }
        Screen* screen = nullptr;
        if (current >= 0 && current < ScreenId::COUNT) {
            screen = screens[current];
        }
        if (screen != nullptr) {
            screen->update(dt, gameState);
        }
        int next = ScreenId::STAY;
        if (screen != nullptr) {
            next = screen->nextScreen();
        }
        if (next == ScreenId::QUIT) {
            window.close();
            break;
        }
        if (next != ScreenId::STAY && next >= 0 && next < ScreenId::COUNT) {
            current = next;
            if (screens[current] != nullptr) {
                screens[current]->onEnter(gameState);
            }
        }
        window.clear(Theme::color(Theme::BACKGROUND));
        if (current >= 0 && current < ScreenId::COUNT && screens[current] != nullptr) {
            screens[current]->draw(window, gameState);
        }
        window.display();
        const sf::Time spent = clock.getElapsedTime();
        if (spent < frameTime) {
            sf::sleep(frameTime - spent);
        }
    }
}

GameState& ScreenManager::state() {
    return gameState;
}
