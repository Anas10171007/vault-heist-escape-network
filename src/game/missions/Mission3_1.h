#pragma once
#include "game/MissionBase.h"

#include "algo/AlgoApi.h"
#include "util/UnionFind.h"

#include <string>

class Mission3_1 : public MissionBase {
public:
    Mission3_1();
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
    void decide(bool accept);
    void rebuildComponents();
    void fillChoices(LevelView& out) const;
    std::string edgeLabel(int edgeId) const;

    MstResult reference;
    UnionFind components;
    int sortedIds[Limits::MAX_E];
    bool shouldAccept[Limits::MAX_E];
    bool playerAccepted[Limits::MAX_E];
    int sortedCount;
    int cursor;
    int acceptedWeight;
};
