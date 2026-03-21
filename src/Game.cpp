#include "Game.hpp"
#include <iostream>

Game::Game() {}
Game::~Game() {}

bool Game::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        return false;
    }
    if (!TTF_Init()) {
        std::cerr << "TTF_Init failed: " << SDL_GetError() << "\n";
        SDL_Quit();
        return false;
    }

    window = SDL_CreateWindow(
        "Village Builder",
        GRID_W * TILE_SIZE + UI_BUFFER,
        GRID_H * TILE_SIZE + UI_BAR_HEIGHT + UI_BUFFER,
        SDL_WINDOW_RESIZABLE
        );

    renderer = SDL_CreateRenderer(window, nullptr);

    font = TTF_OpenFont("Arial.ttf", 18);
    if (!font) {
        std::cerr << "Failed to load font: " << SDL_GetError() << "\n";
        return false;
    }

    return true;
}

void Game::shutdown() {
    if (font) TTF_CloseFont(font);
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);

    TTF_Quit();
    SDL_Quit();
}

void Game::run() {
    SDL_Event e;

    while (running) {
        float dt = 0.016f;


        float mouseRX, mouseRY;
        getScaledMousePosition(window, renderer, mouseRX, mouseRY);

        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                running = false;

            if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
                e.button.button == SDL_BUTTON_LEFT)
            {
                handleInput(mouseRX, mouseRY);
            }

            if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
                e.button.button == SDL_BUTTON_RIGHT)
            {
                selectedBuilding = nullptr;
                selected = NONE;
            }
        }

        update(dt);
        render(mouseRX, mouseRY);
    }
}

void Game::handleInput(float mouseRX, float mouseRY) {

    SDL_Point ptt = pixelToTile(mouseRX, mouseRY);

    //checks if building is being selected to build
    int uiSelect = getBuildingSelectionClick(mouseRX, mouseRY);
    if (uiSelect != -1) {
        selected = (BuildingType)uiSelect;
        return;
    }


    if (mouseRY < GRID_H * TILE_SIZE + UI_BUFFER_HALF) {

        for (auto& b : buildings) {

            if (isClickingUpgradeButton(b, mouseRX, mouseRY)) {
                tryUpgrade(b, resources);
                return;
            }

            if (isClickingWorkerArea(b, mouseRX, mouseRY)) {
                if (resources.idleWorkers > 0 &&
                    b.workers < maxWorkers(b))
                {
                    b.workers++;
                    resources.idleWorkers--;
                }
                return;
            }

            if (isClickingBuilding(b, mouseRX, mouseRY)) {
                selectedBuilding = &b;
                return;
            }
        }


        // place new building
        if (selected != NONE) {

            if (selected == TOWN_CENTER && hasTownCenter) {
                std::cout << "Only one Town Center allowed.\n";
                return;
            }

            if (canAfford(selected, resources) &&
                canPlace(selected, ptt.x, ptt.y, buildings))
            {
                payCost(selected, resources);
                applyPlacementBonus(selected, resources);
                buildings.push_back({selected, ptt.x, ptt.y});
                if (selected == TOWN_CENTER)
                    hasTownCenter = true;
            }
        }
    }
    else
    {
        selectedBuilding = nullptr;
    }
}

void Game::update(float dt) {
    productionTimer += dt;
    if (productionTimer >= 1.0f) {
        productionTimer -= 1.0f;

        //building production ticks
        for (auto& b : buildings) {
            int amount = productionAmount(b);

            switch (b.type) {
            case MINE:       resources.metals += amount; break;
            case QUARRY:     resources.stone += amount; break;
            case WOODCUTTER: resources.wood += amount; break;
            case FARM:       resources.food += amount; break;
            default: break;
            }
        }
    }
}

void Game::render(float mouseRX, float mouseRY) {
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);

    drawGrid(renderer);

    for (auto& b : buildings)
        drawBuilding(renderer, font, b, 0.016f, selectedBuilding);

    // outline preview
    if (selected != NONE && mouseRY < GRID_H * TILE_SIZE + UI_BUFFER_HALF) {

        SDL_Point ptt = pixelToTile(mouseRX, mouseRY);
        SDL_FPoint ttp = tileToPixel(ptt.x, ptt.y);

        auto& info = buildingData[selected];

        SDL_FRect r{
            ttp.x,
            ttp.y,
            info.w * (float)TILE_SIZE,
            info.h * (float)TILE_SIZE
        };

        if (canPlace(selected, ptt.x, ptt.y, buildings))
            SDL_SetRenderDrawColor(renderer, 0,255,0,180);
        else
            SDL_SetRenderDrawColor(renderer, 255,0,0,180);

        SDL_RenderRect(renderer, &r);
    }

    drawUIBar(renderer, font, selected, mouseRX, mouseRY);

    drawResourceBar(renderer, font, resources);

    SDL_RenderPresent(renderer);
}
