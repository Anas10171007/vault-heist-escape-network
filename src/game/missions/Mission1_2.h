#pragma once
#include "game/MissionBase.h"

#include "algo/AlgoApi.h"

#include <string>

class Mission1_2 : public MissionBase {
public:
    Mission1_2();
    bool init(const LevelDef& defIn, std::string& message);

    void onVertexClick(int v) override;
    void onEdgeClick(int e) override;
    void onChoice(int c) override;
    void step() override;
    void run() override;
    void restart() override;
    void view(LevelView& out) const override;

protected:
    void buildStage(int stage) override;
    void fillPanels(LevelView& out) const override;
    bool validateResult(std::string& message) override;
    std::string explanationText() const override;
    std::string hintText() const override;
    std::string complexityText() const override;

private:
    mutable Trace quietTrace;
    bool checkStageReferences(const LevelDef& defIn, std::string& message) const;
    void advanceStage();
    void playCorrectMove();
    void markWrong(const char* text);
    void fillChoices(LevelView& out) const;
    void appendLine(PanelSection& section, const std::string& text) const;
    std::string edgeName(int e) const;
    std::string orderLine(int v, int index) const;

    TraversalResult bfsResult;
    TraversalResult dfsResult;
    ComponentsResult compResult;
    CycleResult cycleResult;
    int stageSources[LevelLimits::MAX_STAGES];
    int totalMistakes;
    int cursor;
};
