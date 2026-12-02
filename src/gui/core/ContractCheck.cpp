#include "Theme.h"
#include "../../game/MissionApi.h"

static_assert(Theme::NORMAL == VisState::NORMAL, "state 0 mismatch");
static_assert(Theme::CURRENT == VisState::CURRENT, "state 1 mismatch");
static_assert(Theme::FRONTIER == VisState::FRONTIER, "state 2 mismatch");
static_assert(Theme::VISITED == VisState::VISITED, "state 3 mismatch");
static_assert(Theme::ACCEPTED == VisState::ACCEPTED, "state 4 mismatch");
static_assert(Theme::REJECTED == VisState::REJECTED, "state 5 mismatch");