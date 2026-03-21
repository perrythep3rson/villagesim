#include "Building.hpp"
#include "Resources.hpp"
#include "Config.hpp"
#include <cmath>


//convert to json
BuildingInfo buildingData[BUILDING_COUNT] = {
    {"None", 0,0,0,0,0,0},
    {"Town Center", 3,3, 50,50,0,0},
    {"Mine", 2,2, 30,0,0,0},
    {"Quarry", 2,2, 20,0,0,0},
    {"Woodcutter", 2,2, 0,0,0,0},
    {"Farm", 2,2, 10,0,0,0},
    {"House", 1,1, 10,0,10,0}
};


//placement and cost checking
bool canAfford(BuildingType t, const Resources& r) {
    auto& b = buildingData[t];
    return r.wood >= b.costWood &&
           r.stone >= b.costStone &&
           r.food >= b.costFood &&
           r.metals >= b.costMetals;
}

void payCost(BuildingType t, Resources& r) {
    auto& b = buildingData[t];
    r.wood   -= b.costWood;
    r.stone  -= b.costStone;
    r.food   -= b.costFood;
    r.metals -= b.costMetals;
}

void applyPlacementBonus(BuildingType t, Resources& r)
{
    if(t == HOUSE)
    {
        r.population += 5;
    }

}

bool canPlace(BuildingType t, int gx, int gy, const std::vector<Building>& buildings) {
    auto& info = buildingData[t];

    if(gx < 0 || gy < 0)
    {
        return false;
    }

    //not in bounds of game screen
    if (gx + info.w > GRID_W || gy + info.h > GRID_H)
        return false;

    //checks if buildings overlap
    for (auto& b : buildings) {
        auto& bi = buildingData[b.type];

        for (int x = 0; x < info.w; x++)
            for (int y = 0; y < info.h; y++) {
                int tx = gx + x;
                int ty = gy + y;

                if (tx >= b.x && tx < b.x + bi.w &&
                    ty >= b.y && ty < b.y + bi.h)
                    return false;
            }
    }

    return true;
}


UpgradeCost getUpgradeCost(BuildingType t, int nextLevel) {
    auto& base = buildingData[t];
    float scale = nextLevel * nextLevel; // quadratic scaling

    return {
        (int)(base.costWood   * scale),
        (int)(base.costStone  * scale),
        (int)(base.costFood   * scale),
        (int)(base.costMetals * scale)
    };
}


int maxWorkers(const Building& b) {
    return b.level;
}

int productionAmount(const Building& b) {
    return b.level + b.workers;
}


void applyHouseBonus(Building& b, Resources& r) {
    int bonus = b.level * 5;
    r.population += bonus;
    r.idleWorkers += bonus;
}


bool tryUpgrade(Building& b, Resources& r) {
    if (b.level >= MAX_BUILDING_LEVEL)
        return false;

    UpgradeCost cost = getUpgradeCost(b.type, b.level + 1);

    if (r.wood < cost.wood ||
        r.stone < cost.stone ||
        r.food < cost.food ||
        r.metals < cost.metals)
        return false;


    r.wood   -= cost.wood;
    r.stone  -= cost.stone;
    r.food   -= cost.food;
    r.metals -= cost.metals;

    b.level++;

    if (b.type == HOUSE)
        applyHouseBonus(b, r);

    //add particle animation for upgrading?

    return true;
}
