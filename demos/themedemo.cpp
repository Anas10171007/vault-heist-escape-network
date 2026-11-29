#include "gui/core/Theme.h"

#include <SFML/Graphics.hpp>

#include <iomanip>
#include <iostream>

struct Demo
{
    static constexpr const char* SAMPLE =
        "Dist: 0 2 5 INF   Queue: 3 1 4   2>5: 3/7 (+) X, V. C F";

    static constexpr int PALETTE_COUNT = 7;
    static constexpr const char* PALETTE_NAMES[PALETTE_COUNT] = {
        "Background", "Panel fill", "Maze outline", "Text",
        "Dim text", "Edge dot (unused)", "Weight tag fill"
    };
    static constexpr int PALETTE_COLORS[PALETTE_COUNT] = {
        Theme::BACKGROUND, Theme::PANEL_FILL, Theme::MAZE_OUTLINE, Theme::TEXT,
        Theme::DIM_TEXT, Theme::EDGE_DOT_UNUSED, Theme::WEIGHT_TAG_FILL
    };

    // Deliberately off-grid: docs/theme.md allows multiples of 8 only.
    static constexpr unsigned int OFF_GRID_SMALL = 12;
    static constexpr unsigned int OFF_GRID_LARGE = 20;

    static constexpr unsigned int REGULAR_SIZES[5] = {
        Theme::FONT_TAG, Theme::FONT_PANEL_BODY, Theme::FONT_HEADING,
        Theme::FONT_SCREEN_TITLE, Theme::FONT_MENU_TITLE
    };
    static constexpr unsigned int BOLD_SIZES[2] = {
        Theme::FONT_PANEL_BODY, Theme::FONT_HEADING
    };
    static constexpr int REGULAR_COUNT = 5;
    static constexpr int BOLD_COUNT = 2;

    static void drawText(sf::RenderWindow& window, const sf::Font& font,
                         const char* text, unsigned int size,
                         int x, int y, int rgb)
    {
        sf::Text label(font, text, size);
        label.setFillColor(Theme::color(rgb));
        label.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
        window.draw(label);
    }

    static void drawSwatch(sf::RenderWindow& window, const sf::Font& font,
                           const char* name, int rgb, int x, int y)
    {
        sf::RectangleShape box(sf::Vector2f(static_cast<float>(Theme::SPRITE_SIZE),
                                            static_cast<float>(Theme::SPRITE_SIZE)));
        box.setFillColor(Theme::color(rgb));
        box.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
        window.draw(box);
        drawText(window, font, name, Theme::FONT_PANEL_BODY,
                 x, y + Theme::SPRITE_SIZE, Theme::TEXT);
    }

    static void drawState(sf::RenderWindow& window, const sf::Font& font,
                          int state, int x, int y)
    {
        sf::RectangleShape box(sf::Vector2f(static_cast<float>(Theme::SPRITE_SIZE),
                                            static_cast<float>(Theme::SPRITE_SIZE)));
        box.setFillColor(Theme::stateColor(state));
        box.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
        window.draw(box);
        const char* tag = Theme::stateTag(state);
        if (tag[0] != '\0')
        {
            drawText(window, font, tag, Theme::FONT_HEADING,
                     x + Theme::SPRITE_SIZE / 4, y + Theme::SPRITE_SIZE / 4,
                     Theme::BACKGROUND);
        }
    }

    static void printChar(const char* p)
    {
        if (*p == ' ')
        {
            std::cout << "space(32)";
        }
        else
        {
            std::cout << *p;
        }
    }

    static void printMissing(const char* label, const sf::Font& font)
    {
        std::cout << label << ":";
        bool any = false;
        for (const char* p = Theme::ALLOWED_CHARS; *p != '\0'; ++p)
        {
            const char32_t cp = static_cast<char32_t>(static_cast<unsigned char>(*p));
            if (!font.hasGlyph(cp))
            {
                std::cout << ' ';
                printChar(p);
                any = true;
            }
        }
        if (!any)
        {
            std::cout << " none";
        }
        std::cout << '\n';
    }

    static void printGlyphs(const sf::Font& regular, const sf::Font& bold)
    {
        std::cout << "Glyph check (SFML Font::hasGlyph):\n";
        for (const char* p = Theme::ALLOWED_CHARS; *p != '\0'; ++p)
        {
            const char32_t cp = static_cast<char32_t>(static_cast<unsigned char>(*p));
            const bool r = regular.hasGlyph(cp);
            const bool b = bold.hasGlyph(cp);
            std::cout << "  U+" << std::hex << std::setw(4) << std::setfill('0')
                      << static_cast<unsigned int>(cp) << std::dec << ' ';
            printChar(p);
            std::cout << " regular=" << (r ? "yes" : "NO")
                      << " bold=" << (b ? "yes" : "NO") << '\n';
        }
        printMissing("Missing regular", regular);
        printMissing("Missing bold", bold);
    }
};

int main()
{
    sf::Font regular;
    sf::Font bold;
    if (!regular.openFromFile(Theme::FONT_REGULAR))
    {
        std::cout << "Cannot load " << Theme::FONT_REGULAR << '\n';
        return 1;
    }
    if (!bold.openFromFile(Theme::FONT_BOLD))
    {
        std::cout << "Cannot load " << Theme::FONT_BOLD << '\n';
        return 1;
    }
    regular.setSmooth(false);
    bold.setSmooth(false);
    Demo::printGlyphs(regular, bold);

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Escape Network");
    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
            }
        }

        window.clear(Theme::color(Theme::BACKGROUND));

        const int margin = Theme::FONT_PANEL_BODY;
        const int step = Theme::SPRITE_SIZE + margin;
        int x = margin;
        const int paletteY = margin;
        for (int i = 0; i < Demo::PALETTE_COUNT; ++i)
        {
            Demo::drawSwatch(window, regular, Demo::PALETTE_NAMES[i],
                             Demo::PALETTE_COLORS[i], x, paletteY);
            x += step;
        }

        int y = paletteY + Theme::SPRITE_SIZE + Theme::FONT_PANEL_BODY + Theme::FONT_HEADING;
        x = margin;
        for (int i = 0; i < Theme::STATE_COUNT; ++i)
        {
            Demo::drawState(window, bold, i, x, y);
            x += step;
        }
        y += Theme::SPRITE_SIZE + Theme::FONT_HEADING + margin;

        for (int i = 0; i < Demo::REGULAR_COUNT; ++i)
        {
            Demo::drawText(window, regular, Demo::SAMPLE, Demo::REGULAR_SIZES[i],
                           margin, y, Theme::TEXT);
            y += static_cast<int>(Demo::REGULAR_SIZES[i]) + margin;
        }
        for (int i = 0; i < Demo::BOLD_COUNT; ++i)
        {
            Demo::drawText(window, bold, Demo::SAMPLE, Demo::BOLD_SIZES[i],
                           margin, y, Theme::TEXT);
            y += static_cast<int>(Demo::BOLD_SIZES[i]) + margin;
        }

        y += margin;
        Demo::drawText(window, regular, "off-grid 12", Demo::OFF_GRID_SMALL,
                       margin, y, Theme::DIM_TEXT);
        Demo::drawText(window, regular, Demo::SAMPLE, Demo::OFF_GRID_SMALL,
                       margin + Theme::FONT_SCREEN_TITLE, y, Theme::TEXT);
        y += static_cast<int>(Demo::OFF_GRID_SMALL) + margin;
        Demo::drawText(window, regular, "off-grid 20", Demo::OFF_GRID_LARGE,
                       margin, y, Theme::DIM_TEXT);
        Demo::drawText(window, regular, Demo::SAMPLE, Demo::OFF_GRID_LARGE,
                       margin + Theme::FONT_SCREEN_TITLE, y, Theme::TEXT);

        window.display();
    }

    return 0;
}
