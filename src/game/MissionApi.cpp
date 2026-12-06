#include "game/MissionApi.h"

void LevelView::clear() {
    vertexCount = 0;
    edgeCount = 0;
    sectionCount = 0;
    choiceCount = 0;
    for (int i = 0; i < MAX_SECTIONS; i++) {
        sections[i].title = "";
        sections[i].lineCount = 0;
        sections[i].highlightLine = -1;
        for (int j = 0; j < PanelSection::MAX_LINES; j++) {
            sections[i].lines[j] = "";
        }
    }
    for (int i = 0; i < MAX_CHOICES; i++) {
        choices[i].text = "";
        choices[i].enabled = false;
    }
    message = "";
    heat = 0;
    capacity = 0;
    mistakes = 0;
    mistakeBudget = 0;
    status = MissionStatus::PLAYING;
    stars = 0;
    referenceAnswer = "";
    explanation = "";
    complexity = "";
    title = "";
    objective = "";
}