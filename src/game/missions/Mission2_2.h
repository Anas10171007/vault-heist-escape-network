#pragma once
#include "game/MissionBase.h"

#include "algo/AlgoApi.h"

#include <string>

class Mission2_2 : public MissionBase {
public:
    Mission2_2();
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
    bool checkReferences(const LevelDef& defIn, std::string& message) const;
    void computeWitness(const Graph& g, const PathResult& result, int* out,
                        int& count) const;
    bool inWitness(int v) const;
    bool relaxable(int e, int& from, int& to, int& candidate) const;
    void relaxEdge(int e);
    void clearCurrentEdges();
    void advancePass();
    void acceptPathEdge(int e);
    void advanceStage();
    void finishStage1();
    void finishStage2();
    void markWrong(const char* text);
    void playCorrectMove();
    void fillChoices(LevelView& out) const;
    void appendLine(PanelSection& section, const std::string& text) const;
    std::string distanceLine(int v) const;
    std::string edgeName(int e) const;
    PathResult playerResult(int cycleVertex) const;

    PathResult reference;
    int stageSources[LevelLimits::MAX_STAGES];
    int dist[Limits::MAX_V];
    int parent[Limits::MAX_V];
    int parentEdge[Limits::MAX_V];
    int witness[Limits::MAX_V];
    int pathEdges[Limits::MAX_E];
    bool pathMask[Limits::MAX_E];
    bool clickedPath[Limits::MAX_E];
    int sourceVertex;
    int targetVertex;
    int pass;
    int passLimit;
    int lastRelaxed;
    int expectedPathCount;
    int expectedHeat;
    int pathCount;
    int pathHeat;
    int witnessCount;
    int choice;
    int clickedVertex;
    int phase;
    int carriedMistakes;
    int carriedPathHeat;
};
