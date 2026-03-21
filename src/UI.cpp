#include "UI.hpp"

UIRect getBuildingSelectRect(int index) {
    return {
        (float)(index * 100),
        (float)(GRID_H * TILE_SIZE) + UI_BUFFER,
        100.0f,
        80.0f
    };
}

UIRect getUpgradeButtonRect(float bx, float by) {
    return {
        bx,
        by - 22.0f,
        70.0f,
        20.0f
    };
}

UIRect getWorkerAreaRect(float bx, float by, float bw, float bh) {
    return {
        bx,
        by + bh + 2.0f,
        bw,
        20.0f
    };
}

bool uiHit(const UIRect& r, float mx, float my) {
    return mx >= r.x && mx <= r.x + r.w &&
           my >= r.y && my <= r.y + r.h;
}

int getSelectedBuildingFromUI(float mx, float my) {
    if (my < GRID_H * TILE_SIZE)
        return -1;

    for (int i = 1; i < BUILDING_COUNT; i++) {
        UIRect r = getBuildingSelectRect(i - 1);
        if (uiHit(r, mx, my))
            return i;
    }

    return -1;
}


bool isHoveringUpgradeButton(const Building& b, float mx, float my) {
    auto& info = buildingData[b.type];

    float bx = b.x * TILE_SIZE;
    float by = b.y * TILE_SIZE;

    UIRect btn = getUpgradeButtonRect(bx, by);
    return uiHit(btn, mx, my);
}

bool isHoveringWorkerArea(const Building& b, float mx, float my) {
    auto& info = buildingData[b.type];

    float bx = b.x * TILE_SIZE;
    float by = b.y * TILE_SIZE;
    float bw = info.w * TILE_SIZE;
    float bh = info.h * TILE_SIZE;

    UIRect r = getWorkerAreaRect(bx, by, bw, bh);
    return uiHit(r, mx, my);
}
