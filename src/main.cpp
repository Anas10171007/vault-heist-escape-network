#include "game/MissionBase.h"
#include "game/MissionFactory.h"
#include "gui/core/Theme.h"
#include "gui/screens/InstructionsScreen.h"
#include "gui/screens/LevelScreen.h"
#include "gui/screens/MapScreen.h"
#include "gui/screens/MenuScreen.h"
#include "gui/screens/ResultScreen.h"
#include "gui/screens/ScreenManager.h"

#include <SFML/Graphics.hpp>

#include <cstring>
#include <iostream>
#include <string>

struct FactoryMissionSource : MissionSource {
    Mission* create(int act, int level, std::string& message) override {
        return MissionFactory::create(act, level, message);
    }

    void release(Mission* mission) override {
        delete mission;
    }
};

static void markImplemented(GameState& state, MissionSource& source) {
    for (int act = 1; act <= 5; ++act) {
        for (int level = 1; level <= 2; ++level) {
            const int index = GameState::campaignIndex(act, level);
            std::string message;
            MissionBase* mission = MissionFactory::create(act, level, message);
            state.implemented[index] = mission != nullptr;
            source.release(mission);
        }
    }
    state.unlockImplemented();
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

static void renderFrame(sf::RenderWindow& window, LevelScreen& screen,
                        GameState& state) {
    window.clear(Theme::color(Theme::BACKGROUND));
    screen.draw(window, state);
    window.display();
}

static bool captureFrame(sf::RenderWindow& window, LevelScreen& screen,
                         GameState& state, const std::string& path) {
    window.clear(Theme::color(Theme::BACKGROUND));
    screen.draw(window, state);
    const bool saved = saveWindow(window, path);
    window.display();
    return saved;
}

static void click(LevelScreen& screen, GameState& state, int x, int y) {
    const sf::Event event(sf::Event::MouseButtonPressed{
        sf::Mouse::Button::Left, sf::Vector2i(x, y)});
    screen.handleEvent(event, state);
}

static int runScreenshots(const std::string& directory,
                          const sf::Font& regular, const sf::Font& bold,
                          MissionSource& source) {
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Escape Network");
    GameState* state = new GameState();
    markImplemented(*state, source);
    state->currentAct = 1;
    state->currentLevel = 1;
    LevelScreen screen(regular, source);
    screen.setBoldFont(bold);
    screen.onEnter(*state);
    screen.update(0.0f, *state);
    bool ok = captureFrame(window, screen, *state,
                           joinPath(directory, "level11-start.png"));
    click(screen, *state, 858, 676);
    screen.update(0.0f, *state);
    ok = captureFrame(window, screen, *state,
                      joinPath(directory, "level11-mid.png")) && ok;
    click(screen, *state, 300, 140);
    screen.update(0.0f, *state);
    renderFrame(window, screen, *state);
    click(screen, *state, 754, 676);
    screen.update(0.0f, *state);
    renderFrame(window, screen, *state);
    click(screen, *state, 858, 676);
    screen.update(0.0f, *state);
    ok = captureFrame(window, screen, *state,
                      joinPath(directory, "level11-result.png")) && ok;
    delete state;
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
    sf::Font regular;
    sf::Font bold;
    if (!regular.openFromFile(Theme::FONT_REGULAR)) {
        std::cout << "Cannot load " << Theme::FONT_REGULAR << '\n';
        return 1;
    }
    if (!bold.openFromFile(Theme::FONT_BOLD)) {
        std::cout << "Cannot load " << Theme::FONT_BOLD << '\n';
        return 1;
    }
    regular.setSmooth(false);
    bold.setSmooth(false);
    if (screenshotMode) {
        FactoryMissionSource source;
        return runScreenshots(screenshotDirectory, regular, bold, source);
    }
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Escape Network");
    FactoryMissionSource source;
    MenuScreen menuScreen;
    InstructionsScreen instructionsScreen;
    MapScreen mapScreen;
    LevelScreen levelScreen(regular, source);
    levelScreen.setBoldFont(bold);
    levelScreen.setBackTarget(ScreenId::MAP);
    ResultScreen resultScreen;

    ScreenManager manager;
    manager.setScreen(ScreenId::MENU, &menuScreen);
    manager.setScreen(ScreenId::INSTRUCTIONS, &instructionsScreen);
    manager.setScreen(ScreenId::MAP, &mapScreen);
    manager.setScreen(ScreenId::LEVEL, &levelScreen);
    manager.setScreen(ScreenId::RESULT, &resultScreen);
    manager.setCurrent(ScreenId::MENU);
    markImplemented(manager.state(), source);
    manager.run(window);
    return 0;
}
