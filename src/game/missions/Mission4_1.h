#pragma once
#include "game/MissionBase.h"

#include "algo/AlgoApi.h"

#include <string>

class Mission4_1 : public MissionBase {
public:
    Mission4_1();
    bool init(const LevelDef& defIn, std::string& message);

    void onVertexClick(int v) override;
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
    bool hasPendingZero() const;
    int nextZeroVertex() const;
    void emitVertex(int v);
    void advanceStage();
    void finishStage();
    void markWrong(const char* text);
    void fillChoices(LevelView& out) const;
    void appendLine(PanelSection& section, const std::string& text) const;
    TopoResult playerResult() const;

    TopoResult reference;
    int indegree[Limits::MAX_V];
    bool emitted[Limits::MAX_V];
    int playerOrder[Limits::MAX_V];
    int orderCount;
    int totalMistakes;
    int phase;
    bool impossible;
};
