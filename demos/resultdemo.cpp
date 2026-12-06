#include "gui/core/Theme.h"
#include "gui/screens/ResultScreen.h"

#include <SFML/Graphics.hpp>
#include <SFML/System/Sleep.hpp>

#include <cstring>
#include <iomanip>
#include <iostream>
#include <string>

static void fillResult(GameState& state, int status, int stars, int mistakes,
                       int budget) {
    state.currentAct = 2;
    state.currentLevel = 1;
    state.hasResult = true;
    state.lastResult.clear();
    state.lastResult.status = status;
    state.lastResult.stars = stars;
    state.lastResult.heat = 6;
    state.lastResult.capacity = 8;
    state.lastResult.mistakes = mistakes;
    state.lastResult.mistakeBudget = budget;
    state.lastResult.referenceAnswer = "Path: 0 2 4";
    state.lastResult.explanation = "Shortest path cost is 6.";
}

static void fillSuccess(GameState& state) {
    fillResult(state, MissionStatus::SUCCESS, 2, 0, 0);
}

static const char* screenName(int id) {
    if (id == ScreenId::LEVEL) {
        return "level";
    }
    if (id == ScreenId::MAP) {
        return "map";
    }
    if (id == ScreenId::MENU) {
        return "menu";
    }
    return "stay";
}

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

static bool saveFrame(sf::RenderWindow& window, const std::string& path) {
    sf::Texture texture(window.getSize());
    texture.update(window);
    sf::Image image = texture.copyToImage();
    if (!image.saveToFile(path)) {
        std::cout << "Cannot save " << path << '\n';
        return false;
    }
    return true;
}

static int runScreenshots(const std::string& directory) {
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Result");
    struct Shot {
        const char* name;
        int status;
        int stars;
        int mistakes;
        int budget;
    };
    Shot shots[3] = {
        {"level11-result.png", MissionStatus::SUCCESS, 2, 0, 0},
        {"result-2-mistakes.png", MissionStatus::SUCCESS, 1, 2, 4},
        {"result-failure.png", MissionStatus::FAILED, 0, 4, 4}
    };
    bool ok = true;
    for (int i = 0; i < 3; ++i) {
        GameState state;
        fillResult(state, shots[i].status, shots[i].stars,
                   shots[i].mistakes, shots[i].budget);
        ResultScreen screen;
        screen.onEnter(state);
        sf::sleep(sf::seconds(1.6f));
        window.clear(Theme::color(Theme::BACKGROUND));
        screen.draw(window, state);
        ok = saveFrame(window, joinPath(directory, shots[i].name)) && ok;
        window.display();
    }
    return ok ? 0 : 1;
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
        return runScreenshots(screenshotDirectory);
    }

    ResultScreen screen;
    GameState state;
    fillSuccess(state);

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Result");
    screen.onEnter(state);

    sf::Clock clock;
    float totalFrameSeconds = 0.0f;
    int frameCount = 0;
    bool reported = false;

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                    continue;
                }
                if (key->code == sf::Keyboard::Key::F) {
                    if (state.lastResult.status == MissionStatus::SUCCESS) {
                        state.lastResult.status = MissionStatus::FAILED;
                        state.lastResult.stars = 0;
                    } else {
                        state.lastResult.status = MissionStatus::SUCCESS;
                        state.lastResult.stars = 2;
                    }
                }
            }
            if (window.isOpen()) {
                screen.handleEvent(*event, state);
            }
        }

        const int next = screen.nextScreen();
        if (next != ScreenId::STAY) {
            std::cout << "next: " << screenName(next)
                      << " act " << state.currentAct
                      << " level " << state.currentLevel << '\n';
            screen.onEnter(state);
        }

        totalFrameSeconds += clock.restart().asSeconds();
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
        screen.draw(window, state);
        window.display();
    }
    return 0;
}
