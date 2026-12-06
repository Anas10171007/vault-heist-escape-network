#include "game/MissionBase.h"
#include "game/MissionFactory.h"
#include "game/ProgressSave.h"
#include "gui/core/Theme.h"
#include "gui/screens/InstructionsScreen.h"
#include "gui/screens/LevelScreen.h"
#include "gui/screens/MapScreen.h"
#include "gui/screens/MenuScreen.h"
#include "gui/screens/ResultScreen.h"
#include "gui/screens/SandboxScreen.h"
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

static bool captureScreen(sf::RenderWindow& window, Screen& screen,
                          GameState& state, const std::string& path) {
    screen.onEnter(state);
    screen.update(0.0f, state);
    window.clear(Theme::color(Theme::BACKGROUND));
    screen.draw(window, state);
    const bool saved = saveWindow(window, path);
    window.display();
    return saved;
}

static bool captureLevelStart(sf::RenderWindow& window, LevelScreen& screen,
                              GameState& state, int act, int level,
                              const std::string& path) {
    state.currentAct = act;
    state.currentLevel = level;
    state.hasResult = false;
    screen.onEnter(state);
    screen.update(0.0f, state);
    return captureFrame(window, screen, state, path);
}

static int runScreenshots(const std::string& directory,
                          const sf::Font& regular, const sf::Font& bold,
                          MissionSource& source) {
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(Theme::WINDOW_WIDTH,
                                                       Theme::WINDOW_HEIGHT)),
                            "Escape Network");
    GameState* state = new GameState();
    LevelScreen levelScreen(regular, source);
    levelScreen.setBoldFont(bold);
    levelScreen.setBackTarget(ScreenId::MAP);
    markImplemented(*state, source);
    state->currentAct = 1;
    state->currentLevel = 1;
    levelScreen.onEnter(*state);
    levelScreen.update(0.0f, *state);
    bool ok = captureFrame(window, levelScreen, *state,
                           joinPath(directory, "level11-start.png"));
    click(levelScreen, *state, 858, 676);
    levelScreen.update(0.0f, *state);
    ok = captureFrame(window, levelScreen, *state,
                      joinPath(directory, "level11-mid.png")) && ok;
    click(levelScreen, *state, 300, 140);
    levelScreen.update(0.0f, *state);
    renderFrame(window, levelScreen, *state);
    click(levelScreen, *state, 754, 676);
    levelScreen.update(0.0f, *state);
    renderFrame(window, levelScreen, *state);
    click(levelScreen, *state, 858, 676);
    levelScreen.update(0.0f, *state);
    ok = captureFrame(window, levelScreen, *state,
                      joinPath(directory, "level11-result.png")) && ok;

    MenuScreen menuScreen;
    InstructionsScreen instructionsScreen;
    MapScreen mapScreen;
    ResultScreen resultScreen;
    ok = captureScreen(window, menuScreen, *state,
                       joinPath(directory, "menu.png")) && ok;
    ok = captureScreen(window, instructionsScreen, *state,
                       joinPath(directory, "instructions.png")) && ok;
    ok = captureScreen(window, mapScreen, *state,
                       joinPath(directory, "map.png")) && ok;

    ok = captureLevelStart(window, levelScreen, *state, 3, 1,
                           joinPath(directory, "level31-start.png")) && ok;
    ok = captureLevelStart(window, levelScreen, *state, 3, 2,
                           joinPath(directory, "level32-start.png")) && ok;
    ok = captureLevelStart(window, levelScreen, *state, 5, 1,
                           joinPath(directory, "level51-start.png")) && ok;
    ok = captureLevelStart(window, levelScreen, *state, 5, 2,
                           joinPath(directory, "level52-start.png")) && ok;

    // Result shot from a finished Track B mission (3.1 Run).
    {
        std::string message;
        Mission* mission = source.create(3, 1, message);
        if (mission != nullptr) {
            mission->run();
            LevelView view;
            mission->view(view);
            state->lastResult = view;
            state->hasResult = true;
            source.release(mission);
            ok = captureScreen(window, resultScreen, *state,
                               joinPath(directory, "result-b.png")) && ok;
        }
    }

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
    SandboxScreen sandboxScreen;

    ScreenManager manager;
    std::string saveMessage;
    ProgressSave::load(manager.state().starsByLevel, manager.state().unlocked,
                       saveMessage);
    manager.setScreen(ScreenId::MENU, &menuScreen);
    manager.setScreen(ScreenId::INSTRUCTIONS, &instructionsScreen);
    manager.setScreen(ScreenId::MAP, &mapScreen);
    manager.setScreen(ScreenId::LEVEL, &levelScreen);
    manager.setScreen(ScreenId::RESULT, &resultScreen);
    manager.setScreen(ScreenId::SANDBOX, &sandboxScreen);
    manager.setCurrent(ScreenId::MENU);
    markImplemented(manager.state(), source);
    manager.run(window);
    ProgressSave::save(manager.state().starsByLevel, saveMessage);
    return 0;
}
