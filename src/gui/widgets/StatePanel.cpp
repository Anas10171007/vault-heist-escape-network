#include "gui/widgets/StatePanel.h"

#include "gui/core/EdgeArt.h"
#include "gui/core/Theme.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include <cmath>
#include <string>

static int lineStep(const sf::Font& font, unsigned int size) {
    const float spacing = font.getLineSpacing(size);
    int step = static_cast<int>(spacing);
    if (static_cast<float>(step) < spacing) {
        ++step;
    }
    if (step < static_cast<int>(size)) {
        step = static_cast<int>(size);
    }
    return step;
}

static int textWidth(const sf::Font& font, const std::string& text, unsigned int size) {
    sf::Text label(font, text, size);
    return static_cast<int>(std::ceil(label.getLocalBounds().size.x));
}

static std::string fitWidth(const sf::Font& font, const std::string& text,
                            unsigned int size, int maxWidth) {
    if (maxWidth <= 0) {
        return "";
    }
    if (textWidth(font, text, size) <= maxWidth) {
        return text;
    }
    const std::string dots = "...";
    if (textWidth(font, dots, size) > maxWidth) {
        return "";
    }
    std::string kept;
    const int count = static_cast<int>(text.size());
    for (int i = 0; i < count; ++i) {
        kept.push_back(text[static_cast<std::string::size_type>(i)]);
        if (textWidth(font, kept + dots, size) > maxWidth) {
            kept.pop_back();
            break;
        }
    }
    return kept + dots;
}

// Word-wrap a logical line into up to maxParts physical rows.
static int wrapLine(const sf::Font& font, const std::string& text,
                    unsigned int size, int maxWidth, std::string* parts,
                    int maxParts) {
    if (maxParts <= 0) {
        return 0;
    }
    if (text.empty()) {
        parts[0] = "";
        return 1;
    }
    if (textWidth(font, text, size) <= maxWidth) {
        parts[0] = text;
        return 1;
    }
    int count = 0;
    int start = 0;
    const int length = static_cast<int>(text.size());
    while (start < length && count < maxParts) {
        while (start < length && text[static_cast<size_t>(start)] == ' ') {
            ++start;
        }
        if (start >= length) {
            break;
        }
        int end = start;
        int lastSpace = -1;
        while (end < length) {
            const int next = end + 1;
            const std::string piece =
                text.substr(static_cast<size_t>(start),
                            static_cast<size_t>(next - start));
            if (textWidth(font, piece, size) > maxWidth) {
                break;
            }
            if (text[static_cast<size_t>(end)] == ' ') {
                lastSpace = end;
            }
            end = next;
        }
        if (end == start) {
            // Single token longer than the row: hard-split with fitWidth.
            parts[count] = fitWidth(font, text.substr(static_cast<size_t>(start)),
                                    size, maxWidth);
            ++count;
            break;
        }
        int cut = end;
        if (end < length && lastSpace > start) {
            cut = lastSpace;
        }
        parts[count] = text.substr(static_cast<size_t>(start),
                                   static_cast<size_t>(cut - start));
        ++count;
        start = cut;
    }
    return count;
}

static void paintText(sf::RenderTarget& target, const sf::Font& font,
                      const std::string& text, unsigned int size,
                      int x, int y, int rgb) {
    sf::Text label(font, text, size);
    const sf::FloatRect bounds = label.getLocalBounds();
    const int tx = x - static_cast<int>(std::round(bounds.position.x));
    const int ty = y - static_cast<int>(std::round(bounds.position.y));
    label.setFillColor(Theme::color(rgb));
    label.setPosition(sf::Vector2f(static_cast<float>(tx), static_cast<float>(ty)));
    target.draw(label);
}

// Returns false after the panel is full. The last visible row is then "...".
// moreRemains reserves that last row so the marker is not left below the box.
static bool drawRow(sf::RenderTarget& target, const sf::Font& font,
                    const std::string& text, unsigned int size, int rgb,
                    int x, int& y, int bottom, int maxWidth, bool moreRemains) {
    const int step = lineStep(font, size);
    const unsigned int dotsSize = static_cast<unsigned int>(Theme::FONT_PANEL_BODY);
    const int dotsStep = lineStep(font, dotsSize);
    const bool rowFits = y + step <= bottom;
    const bool markerFitsAfter = !moreRemains || (y + step + dotsStep <= bottom);
    if (!rowFits || !markerFitsAfter) {
        if (y + dotsStep <= bottom) {
            paintText(target, font, "...", dotsSize, x, y, Theme::TEXT);
            y += dotsStep;
        }
        return false;
    }
    paintText(target, font, fitWidth(font, text, size, maxWidth), size, x, y, rgb);
    y += step;
    return true;
}

void StatePanel::draw(sf::RenderTarget& target, const sf::Font& font,
                      const LevelView& view, float x, float y, float w, float h) {
    const int left = static_cast<int>(std::round(x));
    const int top = static_cast<int>(std::round(y));
    const int width = static_cast<int>(std::round(w));
    const int height = static_cast<int>(std::round(h));
    if (width <= 0 || height <= 0) {
        return;
    }

    sf::VertexArray panel(sf::PrimitiveType::Triangles);
    EdgeArt::appendTagBox(panel,
                           static_cast<float>(left) + static_cast<float>(width) / 2.0f,
                           static_cast<float>(top) + static_cast<float>(height) / 2.0f,
                           static_cast<float>(width),
                           static_cast<float>(height));
    target.draw(panel);

    const int outline = Theme::BEVEL * 2;
    const int pad = Theme::FONT_TAG;
    const int innerLeft = left + outline + pad;
    const int innerRight = left + width - outline - pad;
    const int innerTop = top + outline + pad;
    const int innerBottom = top + height - outline - pad;
    const int innerWidth = innerRight - innerLeft;
    if (innerWidth <= 0 || innerBottom <= innerTop) {
        return;
    }

    int cursor = innerTop;
    int shown = view.sectionCount;
    if (shown < 0) {
        shown = 0;
    }
    if (shown > LevelView::MAX_SECTIONS) {
        shown = LevelView::MAX_SECTIONS;
    }

    const unsigned int titleSize = static_cast<unsigned int>(Theme::FONT_HEADING);
    const unsigned int bodySize = static_cast<unsigned int>(Theme::FONT_PANEL_BODY);
    const int bar = Theme::BEVEL * 2;
    const int dotsStep = lineStep(font, bodySize);

    for (int s = 0; s < shown; ++s) {
        const PanelSection& section = view.sections[s];
        int lines = section.lineCount;
        if (lines < 0) {
            lines = 0;
        }
        if (lines > PanelSection::MAX_LINES) {
            lines = PanelSection::MAX_LINES;
        }

        const int titleStep = lineStep(font, titleSize);
        const int titleBlock = titleStep + bar;
        const bool moreAfterTitle = lines > 0 || (s + 1 < shown);
        const bool titleFits = cursor + titleBlock <= innerBottom;
        const bool titleRoom = !moreAfterTitle || (cursor + titleBlock + dotsStep <= innerBottom);
        if (!titleFits || !titleRoom) {
            drawRow(target, font, "...", bodySize, Theme::TEXT,
                    innerLeft, cursor, innerBottom, innerWidth, false);
            return;
        }

        sf::RectangleShape titleBar(sf::Vector2f(static_cast<float>(innerWidth),
                                                 static_cast<float>(bar)));
        titleBar.setPosition(sf::Vector2f(static_cast<float>(innerLeft),
                                          static_cast<float>(cursor + titleStep)));
        titleBar.setFillColor(Theme::color(Theme::MAZE_OUTLINE));
        target.draw(titleBar);
        paintText(target, font, fitWidth(font, section.title, titleSize, innerWidth),
                  titleSize, innerLeft, cursor, Theme::TEXT);
        cursor += titleBlock;

        for (int i = 0; i < lines; ++i) {
            std::string text = section.lines[i];
            int rgb = Theme::DIM_TEXT;
            if (i == section.highlightLine) {
                text = std::string(">") + text;
                rgb = Theme::TEXT;
            }
            std::string parts[6];
            const int partCount =
                wrapLine(font, text, bodySize, innerWidth, parts, 6);
            for (int p = 0; p < partCount; ++p) {
                const bool more = (p + 1 < partCount) || (i + 1 < lines) ||
                                  (s + 1 < shown);
                if (!drawRow(target, font, parts[p], bodySize, rgb,
                             innerLeft, cursor, innerBottom, innerWidth, more)) {
                    return;
                }
            }
        }

        if (s + 1 < shown) {
            const int nextBlock = lineStep(font, titleSize) + bar;
            if (cursor + Theme::FONT_TAG + nextBlock > innerBottom) {
                drawRow(target, font, "...", bodySize, Theme::TEXT,
                        innerLeft, cursor, innerBottom, innerWidth, false);
                return;
            }
            cursor += Theme::FONT_TAG;
        }
    }
}
