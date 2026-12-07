#pragma once
#include <vector>
#include <SDL.h>

struct LevelObjectData
{
    SDL_Rect rect{};
    int hp = 1;
    SDL_Rect patrol{};
};

inline SDL_Rect DefaultPatrol(SDL_Rect r) { return {r.x+r.w/2-120,r.y+r.h/2-120,240,240}; }

struct LevelData
{
    int worldW = 4000;
    int worldH = 4000;

    SDL_Point playerSpawn{ 200, 200 };

    std::vector<SDL_Rect> obstacles;
    SDL_Rect exitZone{};

    // Gameplay objects
    std::vector<LevelObjectData> enemies;
    std::vector<LevelObjectData> destructibles;
};