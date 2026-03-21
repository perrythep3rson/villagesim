#include "Input.hpp"
#include "Config.hpp"
#include "Coordinates.hpp"

void getScaledMousePosition(SDL_Window* window, SDL_Renderer* renderer,
                            float& outX, float& outY)
{
    float mx, my;
    SDL_GetMouseState(&mx, &my);

    int winW, winH;
    SDL_GetWindowSize(window, &winW, &winH);

    int renW, renH;
    SDL_GetCurrentRenderOutputSize(renderer, &renW, &renH);

    float scaleX = (float)renW / winW;
    float scaleY = (float)renH / winH;

    outX = mx * scaleX;
    outY = my * scaleY;
}


bool isClickingBuilding(const Building& b, float mx, float my)
{
    auto& info = buildingData[b.type];

    SDL_FPoint ttp = tileToPixel(b.x, b.y);

    float bx = ttp.x;
    float by = ttp.y;
    float bw = info.w * TILE_SIZE;
    float bh = info.h * TILE_SIZE;

    return mx >= bx && mx <= bx + bw &&
           my >= by && my <= by + bh;


}


bool isClickingUpgradeButton(const Building& b, float mx, float my)
{
    SDL_FPoint ttp = tileToPixel(b.x, b.y);

    float bx = ttp.x;
    float by = ttp.y;

    UIRect btn = getUpgradeButtonRect(bx, by);
    return uiHit(btn, mx, my);
}


bool isClickingWorkerArea(const Building& b, float mx, float my)
{
    auto& info = buildingData[b.type];

    SDL_FPoint ttp = tileToPixel(b.x, b.y);

    float bx = ttp.x;
    float by = ttp.y;

    float bw = info.w * TILE_SIZE;
    float bh = info.h * TILE_SIZE;

    UIRect r = getWorkerAreaRect(bx, by, bw, bh);
    return uiHit(r, mx, my);
}

int getBuildingSelectionClick(float mx, float my)
{
    if (my < GRID_H * TILE_SIZE)
        return -1;

    for (int i = 1; i < BUILDING_COUNT; i++) {
        UIRect r = getBuildingSelectRect(i - 1);
        if (uiHit(r, mx, my))
            return i;
    }

    return -1;
}
