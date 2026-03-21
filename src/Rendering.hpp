#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>
#include "Building.hpp"
#include "Resources.hpp"
#include "UI.hpp"
#include "Coordinates.hpp"


void drawText(SDL_Renderer* renderer, TTF_Font* font,
              const std::string& text, float x, float y,
              SDL_Color color);

void drawGrid(SDL_Renderer* renderer);


void drawBuilding(SDL_Renderer* renderer, TTF_Font* font,
                  Building& b, float dt, Building* selectedBuilding);

void drawUpgradeButton(SDL_Renderer* renderer, TTF_Font* font,
                       const Building& b, float mouseRX, float mouseRY);

void drawUpgradeTooltip(SDL_Renderer* renderer, TTF_Font* font,
                        const Building& b, float mouseRX, float mouseRY);

void drawWorkerUI(SDL_Renderer* renderer, TTF_Font* font,
                  const Building& b);

void drawBuildingLevel(SDL_Renderer* renderer, TTF_Font* font,
                       const Building& b);


void drawUIBar(SDL_Renderer* renderer, TTF_Font* font,
               BuildingType selected, float mouseRX, float mouseRY);

void drawResourceBar(SDL_Renderer* renderer, TTF_Font* font,
                     const Resources& r);
