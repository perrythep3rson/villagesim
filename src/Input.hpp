#pragma once
#include <SDL3/SDL.h>
#include "UI.hpp"
#include "Building.hpp"
#include "Coordinates.hpp"

void getScaledMousePosition(SDL_Window* window, SDL_Renderer* renderer,
                            float& outX, float& outY);

bool isClickingBuilding(const Building& b, float mx, float my);

bool isClickingUpgradeButton(const Building& b, float mx, float my);

bool isClickingWorkerArea(const Building& b, float mx, float my);

int getBuildingSelectionClick(float mx, float my);
