#pragma once

#include "gui/screens/Screen.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

class MenuScreen : public Screen {
public:
    MenuScreen();

    void handleEvent(const sf::Event& event, GameState& state) override;
    void update(float dt, GameState& state) override;
    void draw(sf::RenderWindow& window, const GameState& state) override;
    int nextScreen() const override;
    void onEnter(GameState& state) override;

protected:
    // Anas may replace this with a decorative scene later.
    virtual void drawBackground(sf::RenderTarget& target);

private:
    void choose(int action);

    sf::Font font;
    bool fontOk;
    int pending;
    float timeSeconds;
};
