#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Vertex.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/System/Vector2.hpp>

struct EdgeArt {

    static void appendEdge(sf::VertexArray& va, float x1, float y1,
                           float x2, float y2, int state, bool directed,
                           int offsetSteps, float trim);

    static sf::Vector2f midpoint(float x1, float y1, float x2, float y2,
                                 int offsetSteps);

    static void appendTagBox(sf::VertexArray& va, float cx, float cy,
                             float w, float h);

    static void drawWeight(sf::RenderTarget& target, const sf::Font& font,
                           float cx, float cy, int weight, int state);

private:
    static void quad(sf::VertexArray& va, int left, int top,
                     int right, int bottom, sf::Color color);

    static void square(sf::VertexArray& va, int left, int top,
                       int size, sf::Color color);

    static int dotSize(int state);
    static int gap(int state);
    static sf::Color edgeColor(int state);

    static void mark(sf::VertexArray& va, float px, float py,
                     int state, sf::Color color);

    static void xMark(sf::VertexArray& va, int cx, int cy, sf::Color color);

    static void arrow(sf::VertexArray& va, float tipX, float tipY,
                      float ux, float uy, float nx, float ny,
                      sf::Color color, float trim);

    static void weightString(char* out, int weight);
};
