#pragma once
#include "game/MissionBase.h"

#include <string>

class Mission1_1 : public MissionBase {
public:
    Mission1_1();
    bool init(const LevelDef& defIn, std::string& message);

    void onVertexClick(int v) override;
    void onEdgeClick(int e) override;
    void onChoice(int c) override;
    void view(LevelView& out) const override;

protected:
    void buildStage(int stage) override;
    void applyStep(const Step& step) override;
    void fillPanels(LevelView& out) const override;
    bool validateResult(std::string& message) override;
    std::string explanationText() const override;
    std::string hintText() const override;
    std::string complexityText() const override;

private:
    int question;
    int rejectedVertex;

    int topDegreeVertex() const;
    int neighbourAnswer() const;
    bool isNeighbourOfZero(int v) const;
    void streetPair(int& a, int& b) const;
    bool edgeBetween(int a, int b) const;
    int degreeAnswer() const;
    int edgeAnswer() const;
    int numericStart(int answer) const;
    int numericCorrectIndex(int answer) const;
    std::string vertexLabel(int v) const;
    std::string questionPrompt() const;
    void fillChoices(LevelView& out) const;
    void resetVertexStates();
    void markStreetFrontier();
    void clearStreetFrontier();
    void clearRejected();
    void markWrong();
};
