#include "gui/core/GraphRenderer.h"

#include "gui/core/SpriteArt.h"

#include "gui/core/Theme.h"

#include <SFML/Graphics.hpp>

#include <iostream>

struct Demo {

    static constexpr int VERTICES = 10;
    static constexpr float VX[VERTICES] = {
        100.0f, 330.0f, 560.0f, 790.0f, 1020.0f,
        120.0f, 350.0f, 580.0f, 810.0f, 1040.0f
    };
    static constexpr float VY[VERTICES] = {
        120.0f, 100.0f, 120.0f, 100.0f, 120.0f,
        350.0f, 330.0f, 350.0f, 330.0f, 350.0f
    };
    static constexpr int VSTATE[VERTICES] = {0, 1, 2, 3, 4, 5, 2, 3, 4, 0};

    static constexpr int EDGES = 15;
    static constexpr int FROM[EDGES] = {0, 1, 2, 3, 0, 1, 2, 3, 4, 5, 6, 7, 8, 6, 8};
    static constexpr int TO[EDGES]   = {1, 2, 3, 4, 5, 6, 7, 8, 9, 6, 7, 8, 9, 8, 6};
    static constexpr int WEIGHT[EDGES] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 1, 2, 3, 4, 5, 6};
    static constexpr int STATE[EDGES]  = {0, 1, 2, 4, 3, 2, 1, 5, 4, 0, 3, 4, 5, 0, 0};
    static constexpr bool DIRECTED[EDGES] = {
        false, true, false, true, false, true, false, true,
        false, true, false, true, false, true, true
    };
    static constexpr int OFFSET[EDGES] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, -1
    };
};

int main() {
    sf::Font font;
    if (!font.openFromFile(Theme::FONT_REGULAR)) {
        std::cout << "Cannot load " << Theme::FONT_REGULAR << '\n';
        return 1;
    }
    font.setSmooth(false);

    RenderGraph graph;
    int original[Demo::VERTICES];
    for (int i = 0; i < Demo::VERTICES; ++i) {
        graph.addVertex(Demo::VX[i], Demo::VY[i], Demo::VSTATE[i], i);
        original[i] = Demo::VSTATE[i];
    }
    for (int i = 0; i < Demo::EDGES; ++i) {
        graph.addEdge(Demo::FROM[i], Demo::TO[i], Demo::WEIGHT[i],
                      Demo::STATE[i], Demo::DIRECTED[i], Demo::OFFSET[i], true);
    }
    bool blank = false;

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Escape Network");
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else if (key->code == sf::Keyboard::Key::Space) {
                    for (int i = 0; i < graph.vertexCount; ++i) {
                        graph.vstate[i] = blank ? original[i] : 0;
                    }
                    blank = !blank;
                }
            }
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    const float px = static_cast<float>(mouse->position.x);
                    const float py = static_cast<float>(mouse->position.y);
                    const int v = GraphRenderer::vertexAt(graph, px, py);
                    if (v >= 0) {
                        std::cout << "vertex " << graph.vid[v] << '\n';
                    } else {
                        const int e = GraphRenderer::edgeAt(graph, px, py);
                        if (e >= 0) {
                            std::cout << "edge " << e << " ("
                                      << graph.vid[graph.efrom[e]] << "-"
                                      << graph.vid[graph.eto[e]] << ")\n";
                        } else {
                            std::cout << "none\n";
                        }
                    }
                }
            }
        }

        window.clear(Theme::color(Theme::BACKGROUND));
        GraphRenderer::draw(window, font, graph, 2, SpriteArt::RIGHT);
        window.display();
    }

    return 0;
}
