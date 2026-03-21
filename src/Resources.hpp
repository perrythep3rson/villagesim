#pragma once
#include <string>

struct Resources {
    int wood = 200;
    int stone = 100;
    int food = 100;
    int metals = 0;

    int population = 0;
    int idleWorkers = 0;
};

std::string formatResources(const Resources& r);
