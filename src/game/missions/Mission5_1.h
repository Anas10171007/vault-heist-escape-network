#pragma once
#include "game/MissionBase.h"

#include "algo/AlgoApi.h"

#include <string>

class Mission5_1 : public MissionBase {
public:
    Mission5_1();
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

private:
    mutable Trace quietTrace;
    bool isTargetEdge(int e) const;
    bool isTargetVertex(int v) const;
    int targetCount() const;
    int selectedCount() const;
    void tryAdvance();
    void selectAllCorrect();
    void fillChoices(LevelView& out) const;

    BridgeResult reference;
    bool selectedEdge[Limits::MAX_E];
    bool selectedVertex[Limits::MAX_V];
    int mode;
    int carriedMistakes;
};
