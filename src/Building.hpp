#pragma once
#include <string>
#include <vector>
#include "Config.hpp"

enum BuildingType {
    NONE,
    TOWN_CENTER,
    MINE,
    QUARRY,
    WOODCUTTER,
    FARM,
    HOUSE,
    BUILDING_COUNT
};

struct BuildingInfo {
    std::string name;
    int w, h;
    int costWood, costStone, costFood, costMetals;
};

extern BuildingInfo buildingData[BUILDING_COUNT];

struct Resources;

struct Building {
    BuildingType type;
    int x, y;
    int level = 1;
    int workers = 0;
    float animTimer = 0.0f;
};

struct UpgradeCost {
    int wood;
    int stone;
    int food;
    int metals;
};


//building logic
bool canAfford(BuildingType t, const Resources& r);
bool canPlace(BuildingType t, int gx, int gy, const std::vector<Building>& buildings);
void payCost(BuildingType t, Resources& r);


UpgradeCost getUpgradeCost(BuildingType t, int nextLevel);
bool tryUpgrade(Building& b, Resources& r);

int maxWorkers(const Building& b);
int productionAmount(const Building& b);
void applyHouseBonus(Building& b, Resources& r);
void applyPlacementBonus(BuildingType t, Resources& r);

int getBuildingX(int gx);
int getBuildingY(int gy);

