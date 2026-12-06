#pragma once

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Text.hpp>

#include <string>

#include "gui/core/Theme.h"

struct RenderGraph {

    static constexpr int MAX_V = 16;
    static constexpr int MAX_E = 32;

    int vertexCount;
    float vx[MAX_V];
    float vy[MAX_V];
    int vstate[MAX_V];
    int vid[MAX_V];
    std::string vlabel[MAX_V];

    int edgeCount;
    int efrom[MAX_E];
    int eto[MAX_E];
    int eweight[MAX_E];
    int estate[MAX_E];
    bool edirected[MAX_E];
    int eoffset[MAX_E];
    bool eshowWeight[MAX_E];

    RenderGraph() : vertexCount(0), vx{}, vy{}, vstate{}, vid{}, vlabel{},
                    edgeCount(0), efrom{}, eto{}, eweight{}, estate{},
                    edirected{}, eoffset{}, eshowWeight{} {
    }

    void clear() {
        vertexCount = 0;
        edgeCount = 0;
        for (int i = 0; i < MAX_V; ++i) {
            vlabel[i].clear();
        }
    }

    bool addVertex(float x, float y, int state, int id);
    bool addEdge(int from, int to, int weight, int state,
                 bool directed, int offset, bool showWeight);
    void setLabel(int index, const std::string& label);
};

struct GraphRenderer {

    static void draw(sf::RenderTarget& target, const sf::Font& font,
                     const RenderGraph& graph, int currentFrame, int currentDir);

    static int vertexAt(const RenderGraph& graph, float px, float py);
    static int edgeAt(const RenderGraph& graph, float px, float py);

private:
    static void idText(char* out, int value);
    static float segmentDistance(float px, float py,
                                 float ax, float ay, float bx, float by);
};
