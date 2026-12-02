#include "graph/Graph.h"
#include "algo/Trace.h"
#include "algo/AlgoApi.h"
#include "validate/Validator.h"
#include "game/MissionApi.h"
#include "game/ScoreManager.h"

static_assert(LevelView::MAX_V == Limits::MAX_V, "vertex capacity mismatch");
static_assert(LevelView::MAX_E == Limits::MAX_E, "edge capacity mismatch");