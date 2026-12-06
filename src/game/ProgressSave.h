#pragma once
#include <string>

struct ProgressSave {
    static constexpr const char* PATH = "data/save/progress.txt";

    static bool load(int starsByLevel[10], bool unlocked[10], std::string& message);
    static bool save(const int starsByLevel[10], std::string& message);
};
