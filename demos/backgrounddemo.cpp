#include "gui/core/BackgroundScene.h"

#include "gui/core/Theme.h"

#include <SFML/Graphics.hpp>

#include <cstring>
#include <iomanip>
#include <iostream>
#include <string>

struct Demo {

    static constexpr int LABEL_COUNT = 3;
    static constexpr const char* LABELS[LABEL_COUNT] = {
        "SPACE: FREEZE TIME",
        "D: DIM 0/1",
        "ESCAPE: EXIT"
    };
    static constexpr float SCREENSHOT_TIME = 2.4f;

    static void drawText(sf::RenderWindow& window, const sf::Font& font,
                         const char* text, int size, int x, int y, int color) {
        sf::Text label(font, text, static_cast<unsigned int>(size));
        label.setFillColor(Theme::color(color));
        label.setPosition(sf::Vector2f(static_cast<float>(x),
                                       static_cast<float>(y)));
        window.draw(label);
    }
};

static std::string joinPath(const std::string& directory, const char* name) {
    if (directory.empty()) {
        return std::string(name);
    }
    const char last = directory[directory.size() - 1];
    if (last == '/' || last == '\\') {
        return directory + name;
    }
    return directory + "/" + name;
}

static bool saveWindow(sf::RenderWindow& window, const std::string& path) {
    sf::Texture texture(window.getSize());
    texture.update(window);
    sf::Image image = texture.copyToImage();
    if (!image.saveToFile(path)) {
        std::cout << "Cannot save " << path << '\n';
        return false;
    }
    return true;
}

static int runScreenshot(const std::string& directory) {
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Escape Network");
    window.clear(Theme::color(Theme::BACKGROUND));
    BackgroundScene::draw(window, Demo::SCREENSHOT_TIME, Theme::WINDOW_WIDTH,
                          Theme::WINDOW_HEIGHT, 0);
    const bool saved = saveWindow(window, joinPath(directory, "background.png"));
    window.display();
    return saved ? 0 : 1;
}

int main(int argc, char** argv) {
    std::string screenshotDirectory;
    bool screenshotMode = false;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--screenshot-dir") == 0 && i + 1 < argc) {
            screenshotDirectory = argv[i + 1];
            screenshotMode = true;
            ++i;
        }
    }
    if (screenshotMode) {
        return runScreenshot(screenshotDirectory);
    }

    sf::Font font;
    if (!font.openFromFile(Theme::FONT_REGULAR)) {
        std::cout << "Cannot load " << Theme::FONT_REGULAR << '\n';
        return 1;
    }
    font.setSmooth(false);

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Escape Network");

    sf::Clock clock;
    float timeSeconds = 0.0f;
    float totalFrameSeconds = 0.0f;
    int frameCount = 0;
    bool frozen = false;
    bool reported = false;
    int dim = 0;

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else if (key->code == sf::Keyboard::Key::Space) {
                    frozen = !frozen;
                } else if (key->code == sf::Keyboard::Key::D) {
                    dim = dim == 0 ? 1 : 0;
                }
            }
        }

        const float dt = clock.restart().asSeconds();
        if (!frozen) {
            timeSeconds += dt;
        }
        totalFrameSeconds += dt;
        ++frameCount;
        if (!reported && frameCount >= 300) {
            const float average = totalFrameSeconds * 1000.0f /
                                  static_cast<float>(frameCount);
            std::cout << "average frame time over 300 frames ms: "
                      << std::fixed << std::setprecision(2) << average
                      << std::endl;
            reported = true;
        }

        window.clear(Theme::color(Theme::BACKGROUND));
        BackgroundScene::draw(window, timeSeconds, Theme::WINDOW_WIDTH,
                              Theme::WINDOW_HEIGHT, dim);
        Demo::drawText(window, font, "ESCAPE NETWORK", Theme::FONT_MENU_TITLE,
                       40, 40, Theme::ACCENT_GOLD);
        for (int i = 0; i < Demo::LABEL_COUNT; ++i) {
            Demo::drawText(window, font, Demo::LABELS[i],
                           Theme::FONT_HEADING, 40, 120 + i * 40,
                           Theme::TEXT);
        }
        window.display();
    }

    return 0;
}
