#include "gui/core/Theme.h"

#include <cstdint>

sf::Color Theme::color(int rgb) {

    return sf::Color(static_cast<std::uint8_t>((rgb >> 16) & 0xFF),
                     static_cast<std::uint8_t>((rgb >> 8) & 0xFF),
                     static_cast<std::uint8_t>(rgb & 0xFF));
}

sf::Color Theme::stateColor(int state) {

    if (state == CURRENT)  return color(VERTEX_CURRENT);
    if (state == FRONTIER) return color(VERTEX_FRONTIER);
    if (state == VISITED)  return color(VERTEX_VISITED);
    if (state == ACCEPTED) return color(VERTEX_ACCEPTED);
    if (state == REJECTED) return color(VERTEX_REJECTED);
    return color(VERTEX_UNVISITED);
}

const char* Theme::stateTag(int state) {

    if (state == CURRENT)  return "C";
    if (state == FRONTIER) return "F";
    if (state == VISITED)  return "V";
    if (state == ACCEPTED) return "+";
    if (state == REJECTED) return "X";
    return "";
}
