#pragma once
#include <vector>
#include "Building.hpp"
#include "Resources.hpp"
#include "Config.hpp"

struct UIRect {
    float x, y, w, h;
};


UIRect getBuildingSelectRect(int index);
UIRect getUpgradeButtonRect(float bx, float by);
UIRect getWorkerAreaRect(float bx, float by, float bw, float bh);

bool uiHit(const UIRect& r, float mx, float my);

int getSelectedBuildingFromUI(float mx, float my);
bool isHoveringUpgradeButton(const Building& b, float mx, float my);
bool isHoveringWorkerArea(const Building& b, float mx, float my);


