#include "Rendering.hpp"
#include "Config.hpp"
#include "UI.hpp"
#include "Resources.hpp"
#include "Coordinates.hpp"


SDL_Texture* renderTextTexture(SDL_Renderer* renderer, TTF_Font* font,
                               const std::string& text, SDL_Color color,
                               int& outW, int& outH)
{
    SDL_Surface* surface = TTF_RenderText_Solid(
        font, text.c_str(), text.size(), color);

    if (!surface) return nullptr;

    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surface);
    outW = surface->w;
    outH = surface->h;
    SDL_DestroySurface(surface);
    return tex;
}

void drawText(SDL_Renderer* renderer, TTF_Font* font,
              const std::string& text, float x, float y,
              SDL_Color color)
{
    int tw, th;
    SDL_Texture* tex = renderTextTexture(renderer, font, text, color, tw, th);
    if (!tex) return;

    SDL_FRect dst{ x, y, (float)tw, (float)th };
    SDL_RenderTexture(renderer, tex, nullptr, &dst);
    SDL_DestroyTexture(tex);
}


void drawGrid(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);

    for (int x = 0; x < GRID_W; x++)
        for (int y = 0; y < GRID_H; y++) {
            SDL_FRect r{
                float(x * TILE_SIZE + UI_BUFFER_HALF),
                float(y * TILE_SIZE + UI_BUFFER_HALF),
                float(TILE_SIZE),
                float(TILE_SIZE)
            };
            SDL_RenderRect(renderer, &r);
        }
}


void drawBuilding(SDL_Renderer* renderer, TTF_Font* font,
                  Building& b, float dt, Building* selectedBuilding)
{
    auto& info = buildingData[b.type];

    SDL_FPoint ttp = tileToPixel(b.x, b.y);

    SDL_FRect r{
        ttp.x,
        ttp.y,
        float(info.w * TILE_SIZE),
        float(info.h * TILE_SIZE)
    };

    switch (b.type) {
    case TOWN_CENTER: SDL_SetRenderDrawColor(renderer, 200,200,0,255); break;
    case MINE:        SDL_SetRenderDrawColor(renderer, 150,150,150,255); break;
    case QUARRY:      SDL_SetRenderDrawColor(renderer, 100,100,100,255); break;
    case WOODCUTTER:  SDL_SetRenderDrawColor(renderer, 0,150,0,255); break;
    case FARM:        SDL_SetRenderDrawColor(renderer, 150,100,0,255); break;
    case HOUSE:       SDL_SetRenderDrawColor(renderer, 0,150,200,255); break;
    default: break;
    }

    SDL_RenderFillRect(renderer, &r);

    drawBuildingLevel(renderer, font, b);

    drawWorkerUI(renderer, font, b);

    if (&b == selectedBuilding)
        drawUpgradeButton(renderer, font, b, -1, -1);

    if (&b == selectedBuilding)
        drawUpgradeTooltip(renderer, font, b, -1, -1);

}

void drawBuildingLevel(SDL_Renderer* renderer, TTF_Font* font,
                       const Building& b)
{
    SDL_FPoint ttp = tileToPixel(b.x, b.y);

    float x = ttp.x + 4;
    float y = ttp.y + 4;

    drawText(renderer, font,
             "Lv" + std::to_string(b.level),
             x, y,
             SDL_Color{255,255,255,255});
}


void drawWorkerUI(SDL_Renderer* renderer, TTF_Font* font,
                  const Building& b)
{
    auto& info = buildingData[b.type];
    SDL_FPoint ttp = tileToPixel(b.x, b.y);

    float x = ttp.x;
    float y = ttp.y + info.h * TILE_SIZE + 2;

    std::string w =
        "Workers: " + std::to_string(b.workers) +
        "/" + std::to_string(maxWorkers(b));

    drawText(renderer, font, w, x, y, SDL_Color{255,255,255,255});
}

void drawUpgradeButton(SDL_Renderer* renderer, TTF_Font* font,
                       const Building& b, float mouseRX, float mouseRY)
{

    SDL_FPoint ttp = tileToPixel(b.x, b.y);

    float bx = ttp.x;
    float by = ttp.y;

    UIRect btn = getUpgradeButtonRect(bx, by);

    SDL_SetRenderDrawColor(renderer, 120,120,120,255);

    SDL_FRect r{ btn.x, btn.y, btn.w, btn.h };
    SDL_RenderFillRect(renderer, &r);

    drawText(renderer, font, "Upgrade",
             btn.x + 4, btn.y + 2,
             SDL_Color{255,255,255,255});
}

void drawUpgradeTooltip(SDL_Renderer* renderer, TTF_Font* font,
                        const Building& b, float mouseRX, float mouseRY)
{
    SDL_FPoint ttp = tileToPixel(b.x, b.y);

    UIRect btn = getUpgradeButtonRect(ttp.x, ttp.y);

    UpgradeCost cost = getUpgradeCost(b.type, b.level + 1);

    std::string text =
        "W:" + std::to_string(cost.wood) +
        " S:" + std::to_string(cost.stone) +
        " F:" + std::to_string(cost.food) +
        " M:" + std::to_string(cost.metals);

    SDL_FRect tip{
        btn.x,
        btn.y - 20,
        160,
        18
    };

    SDL_SetRenderDrawColor(renderer, 20,20,20,220);
    SDL_RenderFillRect(renderer, &tip);

    drawText(renderer, font, text, tip.x + 4, tip.y + 2,
             SDL_Color{255,255,255,255});
}


void drawUIBar(SDL_Renderer* renderer, TTF_Font* font,
               BuildingType selected, float mouseRX, float mouseRY)
{
    SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
    SDL_FRect bar{
        0.0f,
        GRID_H * (float)TILE_SIZE + UI_BUFFER,
        GRID_W * (float)TILE_SIZE,
        (float)UI_BAR_HEIGHT
    };
    SDL_RenderFillRect(renderer, &bar);

    SDL_Color white{255,255,255,255};

    for (int i = 1; i < BUILDING_COUNT; i++) {
        UIRect r = getBuildingSelectRect(i - 1);

        bool hovered = uiHit(r, mouseRX, mouseRY);

        SDL_SetRenderDrawColor(renderer,
                               selected == i ? 200 :
                                   hovered ? 160 : 120,
                               selected == i ? 200 :
                                   hovered ? 160 : 120,
                               selected == i ? 200 :
                                   hovered ? 160 : 120,
                               255);

        SDL_FRect rect{ r.x, r.y, r.w, r.h };
        SDL_RenderFillRect(renderer, &rect);

        drawText(renderer, font, buildingData[i].name,
                 r.x + 5, r.y + 5, white);

        // Tooltip for initial placement cost
        if (hovered) {
            auto& info = buildingData[i];

            std::string text =
                "W:" + std::to_string(info.costWood) +
                " S:" + std::to_string(info.costStone) +
                " F:" + std::to_string(info.costFood) +
                " M:" + std::to_string(info.costMetals);

            SDL_FRect tip{
                r.x,
                r.y - 22,
                160,
                20
            };

            SDL_SetRenderDrawColor(renderer, 20,20,20,220);
            SDL_RenderFillRect(renderer, &tip);

            drawText(renderer, font, text, tip.x + 4, tip.y + 2,
                     SDL_Color{255,255,255,255});
        }
    }
}

void drawResourceBar(SDL_Renderer* renderer, TTF_Font* font,
                     const Resources& r)
{
    std::string text = formatResources(r);
    drawText(renderer, font, text, 10, 5, SDL_Color{255,255,255,255});
}
