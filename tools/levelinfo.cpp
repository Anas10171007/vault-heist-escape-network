#include <iostream>
#include <cstdlib>
#include "game/LevelManager.h"

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cout << "usage: levelinfo act level" << std::endl;
        return 1;
    }
    LevelDef* d = new LevelDef();
    std::string msg;
    bool ok = LevelManager::load(std::atoi(argv[1]), std::atoi(argv[2]), *d, msg);
    if (!ok) {
        std::cout << "error: " << msg << std::endl;
        delete d;
        return 1;
    }
    std::cout << LevelManager::describe(*d) << std::endl;
    delete d;
    return 0;
}