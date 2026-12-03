#pragma once
#include <vector>
#include <array>
#include "types.hpp"
#include "worldgen/worldgen.hpp"

inline constexpr int TILE_SIZE = 16;

struct GameState {
    float WindowWidth, WindowHeight;
    vec2 screen_to_origin = {0, 0};
    std::array<Chunk *, WORLD_WIDTH * WORLD_HEIGHT> chunks;
    vec2 screen_center = {};
    vec2 chunk_screen_center = {};
    int chunks_freed = 0, chunks_allocated = 0;
};

void GameInit(GameState &s);

void GameUpdate(GameState &s);

void GameRender(GameState &s);

void GameExit(GameState &s);

vec2 GetTilePosition(vec2 pos);
