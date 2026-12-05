#pragma once

#include <string>

class MissionBase;

struct MissionFactory {
    static MissionBase* create(int act, int level, std::string& message);
};
