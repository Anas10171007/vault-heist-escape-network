#pragma once

#include "gui/screens/Screen.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/System/Clock.hpp>

class ResultScreen : public Screen {
public:
    ResultScreen();

    void handleEvent(const sf::Event& event, GameState& state) override;
    void update(float dt, GameState& state) override;
    void draw(sf::RenderWindow& window, const GameState& state) override;
    int nextScreen() const override;
    void onEnter(GameState& state) override;

private:
    void choose(int action, GameState& state);

    sf::Font font;
    sf::Clock starClock;
    bool fontOk;
    int pending;
};
