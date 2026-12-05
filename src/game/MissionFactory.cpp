#include "game/MissionFactory.h"

#include "game/LevelManager.h"
#include "game/MissionBase.h"
#include "game/missions/Mission1_1.h"

#include <string>

static MissionBase* createMission1_1(std::string& message) {
    LevelDef* def = new LevelDef();
    if (!LevelManager::load(1, 1, *def, message)) {
        delete def;
        return nullptr;
    }
    Mission1_1* mission = new Mission1_1();
    if (!mission->init(*def, message)) {
        delete mission;
        delete def;
        return nullptr;
    }
    delete def;
    return mission;
}

MissionBase* MissionFactory::create(int act, int level, std::string& message) {
    switch (act) {
    case 1:
        switch (level) {
        case 1:
            return createMission1_1(message);
        default:
            break;
        }
        break;
    default:
        break;
    }
    if (act >= 1 && act <= 5 && level >= 1 && level <= 2) {
        message = "mission not implemented yet";
    } else {
        message = "level " + std::to_string(act) + "." + std::to_string(level) +
                  " not found";
    }
    return nullptr;
}
