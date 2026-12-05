#pragma once
#include "gui/screens/Screen.h"

#include <SFML/Graphics/RenderWindow.hpp>

class ScreenManager {
public:
    ScreenManager();

    void setScreen(int id, Screen* screen);
    void setCurrent(int id);
    void run(sf::RenderWindow& window);
    GameState& state();

private:
    Screen* screens[ScreenId::COUNT];
    GameState gameState;
    int current;
};
