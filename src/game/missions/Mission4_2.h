#pragma once
#include "game/MissionBase.h"

#include "algo/AlgoApi.h"

#include <string>

class Mission4_2 : public MissionBase {
public:
    Mission4_2();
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
    bool conflictsWithGroup(int v, int color) const;
    bool anyConflict() const;
    void clickVertexOnce(int v);
    void forceAssign(int v, int color);
    void advanceTo(int v, int color);
    void advanceStage();
    void finishStage();
    void markWrong(const char* text);
    void fillChoices(LevelView& out) const;
    void appendLine(PanelSection& section, const std::string& text) const;
    BipartiteResult playerResult(int conflictEdge) const;

    BipartiteResult reference;
    int group[Limits::MAX_V];
    int cyclePos[Limits::MAX_V]; // dial: none -> A -> B -> none (advances even on soft reject)
    int assignedCount;
    int conflictEdge;
    int choice;
    int totalMistakes;
    int phase;
};
