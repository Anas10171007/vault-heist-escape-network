#pragma once
#include "game/MissionBase.h"

#include "algo/AlgoApi.h"

#include <string>

class Mission5_2 : public MissionBase {
public:
    Mission5_2();
    bool init(const LevelDef& defIn, std::string& message);

    void onVertexClick(int v) override;
    void onEdgeClick(int e) override;
    void onChoice(int c) override;
    void step() override;
    void run() override;
    void view(LevelView& out) const override;

protected:
    void buildStage(int stage) override;
    void fillPanels(LevelView& out) const override;
    bool validateResult(std::string& message) override;
    std::string explanationText() const override;

private:
    mutable Trace quietTrace;
    void rebuildPath();
    bool edgeOnPath(int e) const;
    void clearPathSelection();
    bool pathComplete() const;
    void applyAugment();
    void enterCutPhase();
    bool isCutEdge(int e) const;
    void fillChoices(LevelView& out) const;

    FlowResult reference;
    int flow[Limits::MAX_E];
    int parentArc[Limits::MAX_V];
    int pathArcs[Limits::MAX_E * 2];
    int pathLength;
    bool pathSelected[Limits::MAX_E * 2];
    bool cutSelected[Limits::MAX_E];
    int source;
    int sink;
    int phase; // 0 augment, 1 cut
    int currentFlow;
};
