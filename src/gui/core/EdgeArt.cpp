#include "gui/core/EdgeArt.h"

#include "gui/core/Theme.h"

#include <cmath>

void EdgeArt::quad(sf::VertexArray& va, int left, int top,
                   int right, int bottom, sf::Color color) {
    const float l = static_cast<float>(left);
    const float t = static_cast<float>(top);
    const float r = static_cast<float>(right);
    const float b = static_cast<float>(bottom);
    va.append(sf::Vertex{{l, t}, color});
    va.append(sf::Vertex{{r, t}, color});
    va.append(sf::Vertex{{l, b}, color});
    va.append(sf::Vertex{{r, t}, color});
    va.append(sf::Vertex{{r, b}, color});
    va.append(sf::Vertex{{l, b}, color});
}

void EdgeArt::square(sf::VertexArray& va, int left, int top,
                     int size, sf::Color color) {
    quad(va, left, top, left + size, top + size, color);
}

int EdgeArt::dotSize(int state) {
    if (state == Theme::CURRENT || state == Theme::ACCEPTED) {
        return Theme::DOT_LARGE;
    }
    if (state == Theme::FRONTIER) {
        return Theme::DOT_MEDIUM;
    }
    if (state == Theme::REJECTED) {
        return Theme::MARK_X;
    }
    return Theme::DOT_SMALL;
}

int EdgeArt::gap(int state) {
    if (state == Theme::CURRENT) {
        return Theme::GAP_CURRENT;
    }
    if (state == Theme::FRONTIER) {
        return Theme::GAP_CANDIDATE;
    }
    if (state == Theme::ACCEPTED) {
        return Theme::GAP_ACCEPTED;
    }
    if (state == Theme::REJECTED) {
        return Theme::GAP_REJECTED;
    }
    return Theme::GAP_UNUSED;
}

sf::Color EdgeArt::edgeColor(int state) {
    if (state == Theme::NORMAL) {
        return Theme::color(Theme::EDGE_DOT_UNUSED);
    }
    if (state == Theme::VISITED) {
        return Theme::stateColor(Theme::VISITED);
    }
    return Theme::stateColor(state);
}

void EdgeArt::xMark(sf::VertexArray& va, int cx, int cy, sf::Color color) {
    const int cells = 4;
    const int cell = Theme::MARK_X / cells;
    const int left = cx - Theme::MARK_X / 2;
    const int top = cy - Theme::MARK_X / 2;
    for (int i = 0; i < cells; ++i) {
        square(va, left + i * cell, top + i * cell, cell, color);
        square(va, left + i * cell, top + (cells - 1 - i) * cell, cell, color);
    }
}

void EdgeArt::mark(sf::VertexArray& va, float px, float py,
                   int state, sf::Color color) {
    const int cx = static_cast<int>(std::round(px));
    const int cy = static_cast<int>(std::round(py));
    if (state == Theme::REJECTED) {
        xMark(va, cx, cy, color);
    } else {
        const int size = dotSize(state);
        square(va, cx - size / 2, cy - size / 2, size, color);
    }
}

void EdgeArt::arrow(sf::VertexArray& va, float tipX, float tipY,
                    float ux, float uy, float nx, float ny,
                    sf::Color color, float trim) {
    const int block = 3;
    const int rows = Theme::ARROWHEAD / block;
    for (int k = 0; k < rows; ++k) {
        const float back = static_cast<float>(k * block);
        if (back > trim) {
            break;
        }
        const int blocks = k + 1;
        const float bx = tipX - ux * back;
        const float by = tipY - uy * back;
        for (int j = 0; j < blocks; ++j) {
            const float spread = static_cast<float>(j - (blocks - 1) * 0.5f) * block;
            const int cx = static_cast<int>(std::round(bx + nx * spread));
            const int cy = static_cast<int>(std::round(by + ny * spread));
            square(va, cx - block / 2, cy - block / 2, block, color);
        }
    }
}

void EdgeArt::appendEdge(sf::VertexArray& va, float x1, float y1,
                         float x2, float y2, int state, bool directed,
                         int offsetSteps, float trim) {
    const float dx = x2 - x1;
    const float dy = y2 - y1;
    const float len = std::sqrt(dx * dx + dy * dy);
    const sf::Color color = edgeColor(state);
    if (len <= 0.0f) {
        mark(va, (x1 + x2) / 2.0f, (y1 + y2) / 2.0f, state, color);
        return;
    }
    const float ux = dx / len;
    const float uy = dy / len;
    const float nx = -uy;
    const float ny = ux;
    const float shift = static_cast<float>(offsetSteps * Theme::PARALLEL_OFFSET);
    const float sx1 = x1 + nx * shift;
    const float sy1 = y1 + ny * shift;
    const float sx2 = x2 + nx * shift;
    const float sy2 = y2 + ny * shift;
    if (directed) {
        arrow(va, sx2, sy2, ux, uy, nx, ny, color, trim);
    }
    const float ax = sx1 + ux * trim;
    const float ay = sy1 + uy * trim;
    const float bx = sx2 - ux * trim;
    const float by = sy2 - uy * trim;
    float span = len - 2.0f * trim;
    if (span < 0.0f) {
        span = 0.0f;
    }
    const int spacing = gap(state);
    const int count = static_cast<int>(std::floor(span / static_cast<float>(spacing)));
    if (count <= 0) {
        if (directed && trim + span / 2.0f > len - static_cast<float>(Theme::ARROWHEAD)) {
            return;
        }
        mark(va, (ax + bx) / 2.0f, (ay + by) / 2.0f, state, color);
        return;
    }
    const float leftover = span - static_cast<float>(count * spacing);
    const float start = leftover / 2.0f + static_cast<float>(spacing) / 2.0f;
    for (int i = 0; i < count; ++i) {
        const float along = start + static_cast<float>(i * spacing);
        if (directed && trim + along > len - static_cast<float>(Theme::ARROWHEAD)) {
            continue;
        }
        mark(va, ax + ux * along, ay + uy * along, state, color);
    }
}

sf::Vector2f EdgeArt::midpoint(float x1, float y1, float x2, float y2,
                               int offsetSteps) {
    const float dx = x2 - x1;
    const float dy = y2 - y1;
    const float len = std::sqrt(dx * dx + dy * dy);
    if (len <= 0.0f) {
        return sf::Vector2f(x1, y1);
    }
    const float shift = static_cast<float>(offsetSteps * Theme::PARALLEL_OFFSET);
    return sf::Vector2f((x1 + x2) / 2.0f - dy / len * shift,
                        (y1 + y2) / 2.0f + dx / len * shift);
}

void EdgeArt::appendTagBox(sf::VertexArray& va, float cx, float cy,
                           float w, float h) {
    const int left = static_cast<int>(std::round(cx - w / 2.0f));
    const int top = static_cast<int>(std::round(cy - h / 2.0f));
    const int right = static_cast<int>(std::round(w));
    const int bottom = static_cast<int>(std::round(h));
    const int outline = 2;
    quad(va, left, top, left + right, top + bottom, Theme::color(Theme::PANEL_FILL));
    quad(va, left, top, left + right, top + outline, Theme::color(Theme::MAZE_OUTLINE));
    quad(va, left, top + bottom - outline, left + right, top + bottom,
         Theme::color(Theme::MAZE_OUTLINE));
    quad(va, left, top, left + outline, top + bottom, Theme::color(Theme::MAZE_OUTLINE));
    quad(va, left + right - outline, top, left + right, top + bottom,
         Theme::color(Theme::MAZE_OUTLINE));
}

void EdgeArt::weightString(char* out, int weight) {
    char digits[16];
    int count = 0;
    bool negative = false;
    int value = weight;
    if (value < 0) {
        negative = true;
        value = -value;
    }
    if (value == 0) {
        digits[count++] = '0';
    }
    while (value > 0) {
        digits[count++] = static_cast<char>('0' + value % 10);
        value /= 10;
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

void EdgeArt::drawWeight(sf::RenderTarget& target, const sf::Font& font,
                         float cx, float cy, int weight, int state) {
    char digits[16];
    weightString(digits, weight);
    sf::Text label(font, digits, Theme::MIN_READ_SIZE);
    const sf::FloatRect bounds = label.getLocalBounds();
    const float textWidth = bounds.size.x;
    const float boxWidth = textWidth + 8.0f;
    const float boxHeight = static_cast<float>(Theme::FONT_HEADING);
    sf::VertexArray box(sf::PrimitiveType::Triangles);
    appendTagBox(box, cx, cy, boxWidth, boxHeight);
    target.draw(box);
    const int tx = static_cast<int>(std::round(cx - textWidth / 2.0f - bounds.position.x));
    const int ty = static_cast<int>(std::round(cy - boxHeight / 2.0f
                                              + (boxHeight - static_cast<float>(Theme::MIN_READ_SIZE)) / 2.0f
                                              - bounds.position.y));
    label.setFillColor(Theme::color(Theme::TEXT));
    label.setPosition(sf::Vector2f(static_cast<float>(tx), static_cast<float>(ty)));
    target.draw(label);
    if (state == Theme::ACCEPTED) {
        sf::Text plus(font, "+", Theme::MIN_READ_SIZE);
        plus.setFillColor(Theme::stateColor(Theme::ACCEPTED));
        const int px = static_cast<int>(std::round(cx + boxWidth / 2.0f + 2.0f));
        plus.setPosition(sf::Vector2f(static_cast<float>(px), static_cast<float>(ty)));
        target.draw(plus);
    }
}
