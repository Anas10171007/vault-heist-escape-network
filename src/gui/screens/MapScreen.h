#pragma once

#include "gui/screens/Screen.h"

#include <SFML/Graphics/Font.hpp>

class MapScreen : public Screen {
public:
    MapScreen();

    void handleEvent(const sf::Event& event, GameState& state) override;
    void update(float dt, GameState& state) override;
    void draw(sf::RenderWindow& window, const GameState& state) override;
    int nextScreen() const override;
    void onEnter(GameState& state) override;

private:
    void moveSelection(int delta, const GameState& state);
    void tryOpen(GameState& state);
    void goMenu();

    sf::Font font;
    bool fontOk;
    int pending;
    int selected;
};
