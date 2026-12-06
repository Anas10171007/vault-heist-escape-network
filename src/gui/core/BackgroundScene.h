#pragma once

#include <SFML/Graphics/RenderTarget.hpp>

struct BackgroundScene {

    static void draw(sf::RenderTarget& target, float timeSeconds,
                     int width, int height, int dim);
};
