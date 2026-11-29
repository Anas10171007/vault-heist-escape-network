#include "gui/core/PixelSprite.h"

#include "gui/core/Theme.h"

#include <cstdint>

sf::Color PixelSprite::mix(sf::Color a, sf::Color b, int percent) {
    const int inv = 100 - percent;
    return sf::Color(static_cast<std::uint8_t>((static_cast<int>(a.r) * inv + static_cast<int>(b.r) * percent) / 100),
                     static_cast<std::uint8_t>((static_cast<int>(a.g) * inv + static_cast<int>(b.g) * percent) / 100),
                     static_cast<std::uint8_t>((static_cast<int>(a.b) * inv + static_cast<int>(b.b) * percent) / 100),
                     a.a);
}

sf::Color PixelSprite::lighten(sf::Color color) {
    return mix(color, sf::Color(static_cast<std::uint8_t>(255), static_cast<std::uint8_t>(255),
                                static_cast<std::uint8_t>(255), static_cast<std::uint8_t>(255)), 35);
}

sf::Color PixelSprite::darken(sf::Color color) {
    return mix(color, sf::Color(static_cast<std::uint8_t>(0), static_cast<std::uint8_t>(0),
                                static_cast<std::uint8_t>(0), static_cast<std::uint8_t>(255)), 35);
}

void PixelSprite::quad(sf::VertexArray& va, float left, float top,
                       float right, float bottom, sf::Color color) {
    va.append(sf::Vertex{{left, top}, color});
    va.append(sf::Vertex{{right, top}, color});
    va.append(sf::Vertex{{left, bottom}, color});
    va.append(sf::Vertex{{right, top}, color});
    va.append(sf::Vertex{{right, bottom}, color});
    va.append(sf::Vertex{{left, bottom}, color});
}

void PixelSprite::append(sf::VertexArray& va, const char* const* rows, int gridSize,
                         const SpritePalette& pal, float x, float y, int scale) {
    const int originX = static_cast<int>(x);
    const int originY = static_cast<int>(y);
    const int bevel = Theme::BEVEL;
    for (int row = 0; row < gridSize; ++row) {
        const char* cells = rows[row];
        for (int col = 0; col < gridSize; ++col) {
            const char key = cells[col];
            sf::Color base;
            if (!pal.find(key, base)) {
                continue;
            }
            const int left = originX + col * scale;
            const int top = originY + row * scale;
            const int right = left + scale;
            const int bottom = top + scale;
            const sf::Color light = lighten(base);
            const sf::Color dark = darken(base);
            quad(va, static_cast<float>(left), static_cast<float>(top),
                 static_cast<float>(right), static_cast<float>(top + bevel), light);
            quad(va, static_cast<float>(left), static_cast<float>(top),
                 static_cast<float>(left + bevel), static_cast<float>(bottom), light);
            quad(va, static_cast<float>(left), static_cast<float>(top),
                 static_cast<float>(right), static_cast<float>(bottom), base);
            quad(va, static_cast<float>(left), static_cast<float>(bottom - bevel),
                 static_cast<float>(right), static_cast<float>(bottom), dark);
            quad(va, static_cast<float>(right - bevel), static_cast<float>(top),
                 static_cast<float>(right), static_cast<float>(bottom), dark);
        }
    }
}
