#include "game/MissionFactory.h"

#include "game/LevelManager.h"
#include "game/MissionBase.h"
#include "game/missions/Mission1_1.h"
#include "game/missions/Mission1_2.h"
#include "game/missions/Mission2_1.h"
#include "game/missions/Mission2_2.h"
#include "game/missions/Mission3_1.h"
#include "game/missions/Mission4_1.h"
#include "game/missions/Mission4_2.h"
#include "game/missions/Mission3_2.h"
#include "game/missions/Mission5_1.h"
#include "game/missions/Mission5_2.h"

#include <string>

template <typename MissionType>
static MissionBase* createLoaded(int act, int level, std::string& message) {
    LevelDef* def = new LevelDef();
    if (!LevelManager::load(act, level, *def, message)) {
        delete def;
        return nullptr;
    }
    MissionType* mission = new MissionType();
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
        if (level == 1) {
            return createLoaded<Mission1_1>(1, 1, message);
        }
        if (level == 2) {
            return createLoaded<Mission1_2>(1, 2, message);
        }
        break;
    case 2:
        if (level == 1) {
            return createLoaded<Mission2_1>(2, 1, message);
        }
        if (level == 2) {
            return createLoaded<Mission2_2>(2, 2, message);
        }
        break;
    case 3:
        if (level == 1) {
            return createLoaded<Mission3_1>(3, 1, message);
        }
        if (level == 2) {
            return createLoaded<Mission3_2>(3, 2, message);
        }
        break;
    case 4:
        if (level == 1) {
            return createLoaded<Mission4_1>(4, 1, message);
        }
        if (level == 2) {
            return createLoaded<Mission4_2>(4, 2, message);
        }
        break;
    case 5:
        if (level == 1) {
            return createLoaded<Mission5_1>(5, 1, message);
        }
        if (level == 2) {
            return createLoaded<Mission5_2>(5, 2, message);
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
