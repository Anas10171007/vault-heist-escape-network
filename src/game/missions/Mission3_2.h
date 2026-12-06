#pragma once
#include "game/MissionBase.h"

#include "algo/AlgoApi.h"

#include <string>

class Mission3_2 : public MissionBase {
public:
    Mission3_2();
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
    void refreshCandidates();
    int cheapestWeight() const;
    bool isCrossing(int edgeId) const;
    void acceptEdge(int edgeId);
    void paintTree();
    std::string edgeLabel(int edgeId) const;

    MstResult reference;
    bool inTree[Limits::MAX_V];
    bool playerAccepted[Limits::MAX_E];
    int acceptedWeight;
    int startVertex;
    int treeCount;
};
