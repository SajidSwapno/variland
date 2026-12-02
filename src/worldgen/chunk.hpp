#pragma once

#include "../types.hpp"

inline constexpr int CHUNK_WIDTH = 16;
inline constexpr int CHUNK_HEIGHT = 16;

struct Chunk {
    vec2 ChunkTilePos = {0};
    vec2 ChunkRelPos = {0};
    int Data[CHUNK_WIDTH * CHUNK_HEIGHT] = {0};
};
