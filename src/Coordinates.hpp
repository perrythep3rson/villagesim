#pragma once
#include <SDL3/SDL.h>

SDL_FPoint tileToPixel(int x, int y);

SDL_Point pixelToTile(float x, float y);
