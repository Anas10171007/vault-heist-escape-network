#pragma once

#include "gui/screens/Screen.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/System/Clock.hpp>

#include <string>

class AnimationController;

class MissionSource {
public:
    virtual ~MissionSource() {}
    virtual Mission* create(int act, int level, std::string& message) = 0;
    virtual void release(Mission* mission) = 0;
};

class LevelScreen : public Screen {
public:
    LevelScreen(const sf::Font& font, MissionSource& source);
    ~LevelScreen() override;

    void setBackTarget(int screenId);
    void setBoldFont(const sf::Font& font);

    void handleEvent(const sf::Event& event, GameState& state) override;
    void update(float dt, GameState& state) override;
    void draw(sf::RenderWindow& window, const GameState& state) override;
    int nextScreen() const override;
    void onEnter(GameState& state) override;

private:
    void releaseMission();
    void refreshView();
    void drawTop(sf::RenderWindow& window, const LevelView& view) const;
    void drawCanvas(sf::RenderWindow& window, const LevelView& view) const;
    void drawPanel(sf::RenderWindow& window, const LevelView& view) const;
    void drawBottom(sf::RenderWindow& window, const LevelView& view) const;
    void drawOverlay(sf::RenderWindow& window, const LevelView& view) const;
    const sf::Font& activeFont() const;

    const sf::Font* fontPtr;
    const sf::Font* boldPtr;
    MissionSource& missionSource;
    Mission* missionPtr;
    AnimationController* controller;
    LevelView* view;
    int backTarget;
    int nextScreenValue;
    int mouseX;
    int mouseY;
    bool sentToResult;
    sf::Clock animationClock;
};
