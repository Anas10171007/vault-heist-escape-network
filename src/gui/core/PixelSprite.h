#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Vertex.hpp>
#include <SFML/Graphics/VertexArray.hpp>

struct SpritePalette {

    static constexpr int CAPACITY = 8;

    char keys[CAPACITY];
    sf::Color colors[CAPACITY];
    int count;

    SpritePalette() : keys{}, colors{}, count(0) {
    }

    bool set(char key, sf::Color color) {
        if (key == '.') {
            return false;
        }
        for (int i = 0; i < count; ++i) {
            if (keys[i] == key) {
                colors[i] = color;
                return true;
            }
        }
        if (count >= CAPACITY) {
            return false;
        }
        keys[count] = key;
        colors[count] = color;
        ++count;
        return true;
    }

    bool find(char key) const {
        if (key == '.') {
            return false;
        }
        for (int i = 0; i < count; ++i) {
            if (keys[i] == key) {
                return true;
            }
        }
        return false;
    }

    bool find(char key, sf::Color& out) const {
        if (key == '.') {
            return false;
        }
        for (int i = 0; i < count; ++i) {
            if (keys[i] == key) {
                out = colors[i];
                return true;
            }
        }
        return false;
    }
};

struct PixelSprite {

    static void append(sf::VertexArray& va, const char* const* rows, int gridSize,
                       const SpritePalette& pal, float x, float y, int scale);

    static sf::Color lighten(sf::Color color);
    static sf::Color darken(sf::Color color);

    static sf::Color mix(sf::Color a, sf::Color b, int percent);

    static void quad(sf::VertexArray& va, float left, float top,
                     float right, float bottom, sf::Color color);
};
