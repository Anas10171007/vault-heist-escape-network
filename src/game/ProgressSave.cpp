#include "game/ProgressSave.h"

#include <cstdio>

bool ProgressSave::load(int starsByLevel[10], bool unlocked[10],
                        std::string& message) {
    for (int i = 0; i < 10; ++i) {
        starsByLevel[i] = 0;
        unlocked[i] = false;
    }
    unlocked[0] = true;
    unlocked[4] = true;
    unlocked[5] = true;
    unlocked[8] = true;
    unlocked[9] = true;

    FILE* file = std::fopen(PATH, "r");
    if (file == nullptr) {
        message = "no save file; starting fresh";
        return true;
    }
    char line[64];
    int index = 0;
    while (index < 10 && std::fgets(line, sizeof(line), file) != nullptr) {
        int stars = 0;
        if (std::sscanf(line, "%d", &stars) != 1) {
            std::fclose(file);
            message = "corrupt save; starting fresh";
            for (int i = 0; i < 10; ++i) {
                starsByLevel[i] = 0;
                unlocked[i] = false;
            }
            unlocked[0] = true;
            unlocked[4] = true;
            unlocked[5] = true;
            unlocked[8] = true;
            unlocked[9] = true;
            return true;
        }
        if (stars < 0) {
            stars = 0;
        }
        if (stars > 3) {
            stars = 3;
        }
        starsByLevel[index] = stars;
        if (stars >= 1 && index < 9) {
            unlocked[index + 1] = true;
        }
        ++index;
    }
    std::fclose(file);
    unlocked[0] = true;
    unlocked[4] = true;
    unlocked[5] = true;
    unlocked[8] = true;
    unlocked[9] = true;
    message = "ok";
    return true;
}

bool ProgressSave::save(const int starsByLevel[10], std::string& message) {
    FILE* file = std::fopen(PATH, "w");
    if (file == nullptr) {
        message = "cannot write save file";
        return false;
    }
    for (int i = 0; i < 10; ++i) {
        std::fprintf(file, "%d\n", starsByLevel[i]);
    }
    std::fclose(file);
    message = "ok";
    return true;
}
