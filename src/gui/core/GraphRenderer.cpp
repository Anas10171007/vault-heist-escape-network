#include "gui/core/GraphRenderer.h"

#include "gui/core/EdgeArt.h"
#include "gui/core/SpriteArt.h"

#include <cmath>

bool RenderGraph::addVertex(float x, float y, int state, int id) {
    if (vertexCount >= MAX_V) {
        return false;
    }
    vx[vertexCount] = x;
    vy[vertexCount] = y;
    vstate[vertexCount] = state;
    vid[vertexCount] = id;
    ++vertexCount;
    return true;
}

bool RenderGraph::addEdge(int from, int to, int weight, int state,
                          bool directed, int offset, bool showWeight) {
    if (edgeCount >= MAX_E || from < 0 || from >= vertexCount ||
        to < 0 || to >= vertexCount) {
        return false;
    }
    efrom[edgeCount] = from;
    eto[edgeCount] = to;
    eweight[edgeCount] = weight;
    estate[edgeCount] = state;
    edirected[edgeCount] = directed;
    eoffset[edgeCount] = offset;
    eshowWeight[edgeCount] = showWeight;
    ++edgeCount;
    return true;
}

void RenderGraph::setLabel(int index, const std::string& label) {
    if (index < 0 || index >= MAX_V) {
        return;
    }
    vlabel[index] = label;
}

void GraphRenderer::idText(char* out, int value) {
    char digits[16];
    int count = 0;
    bool negative = false;
    int n = value;
    if (n < 0) {
        negative = true;
        n = -n;
    }
    if (n == 0) {
        digits[count++] = '0';
    }
    while (n > 0) {
        digits[count++] = static_cast<char>('0' + n % 10);
        n /= 10;
    }
    int len = 0;
    if (negative) {
        out[len++] = '-';
    }
    for (int i = count - 1; i >= 0; --i) {
        out[len++] = digits[i];
    }
    out[len] = '\0';
}

float GraphRenderer::segmentDistance(float px, float py,
                                     float ax, float ay, float bx, float by) {
    const float dx = bx - ax;
    const float dy = by - ay;
    const float len2 = dx * dx + dy * dy;
    if (len2 <= 0.0f) {
        return std::sqrt((px - ax) * (px - ax) + (py - ay) * (py - ay));
    }
    float t = ((px - ax) * dx + (py - ay) * dy) / len2;
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > 1.0f) {
        t = 1.0f;
    }
    const float qx = ax + dx * t;
    const float qy = ay + dy * t;
    return std::sqrt((px - qx) * (px - qx) + (py - qy) * (py - qy));
}

void GraphRenderer::draw(sf::RenderTarget& target, const sf::Font& font,
                         const RenderGraph& graph, int currentFrame, int currentDir) {
    const float half = static_cast<float>(Theme::SPRITE_SIZE) / 2.0f;
    const float trim = half + 4.0f;

    sf::VertexArray edges(sf::PrimitiveType::Triangles);
    for (int i = 0; i < graph.edgeCount; ++i) {
        const int from = graph.efrom[i];
        const int to = graph.eto[i];
        EdgeArt::appendEdge(edges, graph.vx[from], graph.vy[from],
                            graph.vx[to], graph.vy[to], graph.estate[i],
                            graph.edirected[i], graph.eoffset[i], trim);
    }
    target.draw(edges);

    for (int i = 0; i < graph.edgeCount; ++i) {
        if (!graph.eshowWeight[i]) {
            continue;
        }
        const int from = graph.efrom[i];
        const int to = graph.eto[i];
        const sf::Vector2f mid = EdgeArt::midpoint(graph.vx[from], graph.vy[from],
                                                   graph.vx[to], graph.vy[to],
                                                   graph.eoffset[i]);
        EdgeArt::drawWeight(target, font, mid.x, mid.y,
                            graph.eweight[i], graph.estate[i]);
    }

    sf::VertexArray sprites(sf::PrimitiveType::Triangles);
    for (int i = 0; i < graph.vertexCount; ++i) {
        SpriteArt::appendVertex(sprites, graph.vstate[i],
                                graph.vx[i] - half, graph.vy[i] - half,
                                Theme::SPRITE_SCALE, currentFrame, currentDir);
    }
    target.draw(sprites);

    sf::VertexArray boxes(sf::PrimitiveType::Triangles);
    auto addBox = [](sf::VertexArray& va, int left, int top, int right, int bottom) {
        const sf::Color fill = Theme::color(Theme::PANEL_FILL);
        const float l = static_cast<float>(left);
        const float t = static_cast<float>(top);
        const float r = static_cast<float>(right);
        const float b = static_cast<float>(bottom);
        va.append(sf::Vertex{{l, t}, fill});
        va.append(sf::Vertex{{r, t}, fill});
        va.append(sf::Vertex{{l, b}, fill});
        va.append(sf::Vertex{{r, t}, fill});
        va.append(sf::Vertex{{r, b}, fill});
        va.append(sf::Vertex{{l, b}, fill});
    };

    for (int i = 0; i < graph.vertexCount; ++i) {
        char digits[16];
        idText(digits, graph.vid[i]);
        const char* text = digits;
        if (!graph.vlabel[i].empty()) {
            text = graph.vlabel[i].c_str();
        }
        sf::Text label(font, text, Theme::MIN_READ_SIZE);
        const sf::FloatRect bounds = label.getLocalBounds();
        const int tx = static_cast<int>(std::round(graph.vx[i] - bounds.size.x / 2.0f
                                                   - bounds.position.x));
        const int ty = static_cast<int>(std::round(graph.vy[i] + half + 4.0f));
        const int left = static_cast<int>(std::round(static_cast<float>(tx)
                                                     + bounds.position.x)) - 4;
        const int top = static_cast<int>(std::round(static_cast<float>(ty)
                                                    + bounds.position.y)) - 4;
        const int right = static_cast<int>(std::round(static_cast<float>(tx)
                                                      + bounds.position.x
                                                      + bounds.size.x)) + 4;
        const int bottom = static_cast<int>(std::round(static_cast<float>(ty)
                                                       + bounds.position.y
                                                       + bounds.size.y)) + 4;
        addBox(boxes, left, top, right, bottom);

        const char* tag = Theme::stateTag(graph.vstate[i]);
        if (tag[0] != '\0') {
            sf::Text stateTag(font, tag, Theme::MIN_READ_SIZE);
            const sf::FloatRect tagBounds = stateTag.getLocalBounds();
            const int sx = static_cast<int>(std::round(graph.vx[i] + half));
            const int sy = static_cast<int>(std::round(graph.vy[i] - half
                                                       - static_cast<float>(Theme::MIN_READ_SIZE)));
            const int tagLeft = static_cast<int>(std::round(static_cast<float>(sx)
                                                           + tagBounds.position.x)) - 4;
            const int tagTop = static_cast<int>(std::round(static_cast<float>(sy)
                                                          + tagBounds.position.y)) - 4;
            const int tagRight = static_cast<int>(std::round(static_cast<float>(sx)
                                                            + tagBounds.position.x
                                                            + tagBounds.size.x)) + 4;
            const int tagBottom = static_cast<int>(std::round(static_cast<float>(sy)
                                                             + tagBounds.position.y
                                                             + tagBounds.size.y)) + 4;
            addBox(boxes, tagLeft, tagTop, tagRight, tagBottom);
        }
    }
    target.draw(boxes);

    for (int i = 0; i < graph.vertexCount; ++i) {
        char digits[16];
        idText(digits, graph.vid[i]);
        const char* text = digits;
        if (!graph.vlabel[i].empty()) {
            text = graph.vlabel[i].c_str();
        }
        sf::Text label(font, text, Theme::MIN_READ_SIZE);
        label.setFillColor(Theme::color(Theme::TEXT));
        const sf::FloatRect bounds = label.getLocalBounds();
        const int tx = static_cast<int>(std::round(graph.vx[i] - bounds.size.x / 2.0f
                                                   - bounds.position.x));
        const int ty = static_cast<int>(std::round(graph.vy[i] + half + 4.0f));
        label.setPosition(sf::Vector2f(static_cast<float>(tx), static_cast<float>(ty)));
        target.draw(label);

        const char* tag = Theme::stateTag(graph.vstate[i]);
        if (tag[0] != '\0') {
            sf::Text stateTag(font, tag, Theme::MIN_READ_SIZE);
            stateTag.setFillColor(Theme::stateColor(graph.vstate[i]));
            const int sx = static_cast<int>(std::round(graph.vx[i] + half));
            const int sy = static_cast<int>(std::round(graph.vy[i] - half
                                                       - static_cast<float>(Theme::MIN_READ_SIZE)));
            stateTag.setPosition(sf::Vector2f(static_cast<float>(sx), static_cast<float>(sy)));
            target.draw(stateTag);
        }
    }
}

int GraphRenderer::vertexAt(const RenderGraph& graph, float px, float py) {
    const float half = static_cast<float>(Theme::SPRITE_SIZE) / 2.0f;
    for (int i = 0; i < graph.vertexCount; ++i) {
        if (px >= graph.vx[i] - half && px <= graph.vx[i] + half &&
            py >= graph.vy[i] - half && py <= graph.vy[i] + half) {
            return i;
        }
    }
    return -1;
}

int GraphRenderer::edgeAt(const RenderGraph& graph, float px, float py) {
    const float radius = 10.0f;
    for (int i = 0; i < graph.edgeCount; ++i) {
        const int from = graph.efrom[i];
        const int to = graph.eto[i];
        const float dx = graph.vx[to] - graph.vx[from];
        const float dy = graph.vy[to] - graph.vy[from];
        const float len = std::sqrt(dx * dx + dy * dy);
        if (len <= 0.0f) {
            continue;
        }
        const float nx = -dy / len;
        const float ny = dx / len;
        const float shift = static_cast<float>(graph.eoffset[i] * Theme::PARALLEL_OFFSET);
        const float ax = graph.vx[from] + nx * shift;
        const float ay = graph.vy[from] + ny * shift;
        const float bx = graph.vx[to] + nx * shift;
        const float by = graph.vy[to] + ny * shift;
        if (segmentDistance(px, py, ax, ay, bx, by) <= radius) {
            return i;
        }
    }
    return -1;
}
