#pragma once

#include "gui/screens/Screen.h"

#include <SFML/Graphics/Font.hpp>

class InstructionsScreen : public Screen {
public:
    InstructionsScreen();

    void handleEvent(const sf::Event& event, GameState& state) override;
    void update(float dt, GameState& state) override;
    void draw(sf::RenderWindow& window, const GameState& state) override;
    int nextScreen() const override;
    void onEnter(GameState& state) override;

private:
    void goMenu();

    sf::Font font;
    bool fontOk;
    int pending;
};
