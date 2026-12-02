#pragma once
#include <vector>
#include "types.hpp"
#include "worldgen/worldgen.hpp"

inline constexpr int TILE_SIZE = 16;

struct GameState {
    vec2 screen_to_origin = {0, 0};
    std::vector<Chunk *> chunks;
};

void GameInit(GameState &s);

void GameUpdate(GameState &s);

void GameRender(GameState &s);

void GameExit(GameState &s);

vec2 GetTilePosition(vec2 pos);
