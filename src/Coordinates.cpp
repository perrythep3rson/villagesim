#include "Coordinates.hpp"
#include "Config.hpp"

SDL_FPoint tileToPixel(int x, int y)
{
    return SDL_FPoint{
        static_cast<float>(x * TILE_SIZE + UI_BUFFER_HALF),
        static_cast<float>(y * TILE_SIZE + UI_BUFFER_HALF)
    };

}

SDL_Point pixelToTile(float x, float y)
{
    return SDL_Point{
        static_cast<int>((x - UI_BUFFER_HALF) / TILE_SIZE),
        static_cast<int>((y - UI_BUFFER_HALF) / TILE_SIZE )
    };
}

