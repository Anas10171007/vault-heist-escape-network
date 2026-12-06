#pragma once
#include <string>

#include "algo/Trace.h"
#include "game/LevelManager.h"
#include "game/MissionApi.h"
#include "game/ScoreManager.h"
#include "graph/Graph.h"

class MissionBase : public Mission {
public:
    MissionBase();
    ~MissionBase() override;

    bool init(const LevelDef& defIn, std::string& message);

    int stageIndex() const;
    int stageCount() const;
    int stepIndex() const;
    int traceSize() const;
    const Graph& graph() const;

    void step() override;
    void run() override;
    void restart() override;
    int status() const override;
    std::string hint() override;
    void view(LevelView& out) const override;

    void onVertexClick(int v) override;
    void onEdgeClick(int e) override;
    void onChoice(int c) override;

protected:
    virtual void buildStage(int stage) = 0;
    virtual void applyStep(const Step& step);
    virtual void fillPanels(LevelView& out) const;
    virtual bool validateResult(std::string& message);
    virtual std::string explanationText() const;
    virtual std::string hintText() const;
    virtual std::string complexityText() const;

    Trace& trace();
    void setVertexState(int v, int state);
    void setEdgeState(int e, int state);
    int vertexState(int v) const;
    int edgeState(int e) const;
    void addMistake();
    int currentMistakes() const;
    void restoreMistakes(int count);
    void addRouteHeat(int n);
    ScoreManager& score();
    void setMessage(const std::string& text);
    bool nextStage();
    void finish(int cost);

private:
    void beginStage();
    void resetStates();
    void resetRun();
    const Graph& currentGraph() const;

    LevelDef level;
    int stageIdx;
    int stepIdx;
    int statusValue;
    int starsValue;
    int vstate[Limits::MAX_V];
    int estate[Limits::MAX_E];
    ScoreManager scoreManager;
    Trace traceObj;
    std::string messageValue;
    std::string referenceValue;
    std::string explanationValue;
};
