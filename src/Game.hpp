#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>

#include "Building.hpp"
#include "Resources.hpp"
#include "Input.hpp"
#include "Rendering.hpp"
#include "UI.hpp"
#include "Config.hpp"

class Game {
public:
    Game();
    ~Game();

    bool init();
    void run();
    void shutdown();

private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    TTF_Font* font = nullptr;

    // state
    std::vector<Building> buildings;
    Resources resources;
    BuildingType selected = NONE;
    Building* selectedBuilding = nullptr;
    bool hasTownCenter = false;

    float productionTimer = 0.0f;
    bool running = true;

    void handleInput(float mouseRX, float mouseRY);
    void update(float dt);
    void render(float mouseRX, float mouseRY);
};
