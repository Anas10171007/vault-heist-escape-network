#pragma once

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

#include "game/MissionApi.h"

struct StatePanel {
    static void draw(sf::RenderTarget& target, const sf::Font& font,
                     const LevelView& view, float x, float y, float w, float h);
};
