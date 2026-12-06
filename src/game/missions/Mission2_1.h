#pragma once
#include "game/MissionBase.h"

#include "algo/AlgoApi.h"

#include <string>

class Mission2_1 : public MissionBase {
public:
    Mission2_1();
    bool init(const LevelDef& defIn, std::string& message);

    void onVertexClick(int v) override;
    void onEdgeClick(int e) override;
    void step() override;
    void run() override;

protected:
    void buildStage(int stage) override;
    void fillPanels(LevelView& out) const override;
    bool validateResult(std::string& message) override;
    std::string explanationText() const override;
    std::string hintText() const override;
    std::string complexityText() const override;

private:
    mutable Trace quietTrace;
    void computePathEdges();
    bool allSettled() const;
    int minimumTentative() const;
    int nextGuidedVertex() const;
    int nextGuidedEdge() const;
    void settleVertex(int v);
    void clickPathEdge(int e);
    std::string distanceLine(int v) const;
    std::string edgeName(int e) const;
    void appendLine(PanelSection& section, const std::string& text) const;

    PathResult reference;
    int tentative[Limits::MAX_V];
    bool settled[Limits::MAX_V];
    int settleOrder[Limits::MAX_V];
    int pathEdges[Limits::MAX_E];
    int clickedEdges[Limits::MAX_E];
    bool pathEdge[Limits::MAX_E];
    bool clickedPath[Limits::MAX_E];
    int settleCount;
    int pathCount;
    int clickedCount;
    int phase;
    int heatTotal;
    int sourceVertex;
    int targetVertex;
};
