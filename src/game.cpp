#include <cmath>
#include <cstdlib>
#include <raylib.h>
#include "game.hpp"

static i32 terrain[100*100] = {0};
static f32 noise_map[CHUNK_WIDTH] = {0};

static void GenerateTerrain(float *noise, vec2 size, int *terrain_map);
static void GenerateNoise(float *noise, float position, int size, int sample_distance);

void GameInit(GameState &s) {
    // GenerateNoise(noise_map, 0, 50, 8);
    // GenerateTerrain(noise_map, {50, 50}, terrain);
    vec2 chunk_start = {floor(-s.screen_to_origin.x / (CHUNK_WIDTH * TILE_SIZE * WORLD_WIDTH)), floor(-s.screen_to_origin.y / (CHUNK_HEIGHT * TILE_SIZE * WORLD_HEIGHT))};
    for (int i = 0; i < WORLD_HEIGHT; i++) {
        for (int j = 0; j < WORLD_WIDTH; j++) {
            float x = j + float(chunk_start.x), y = i + float(chunk_start.y);

            Chunk *new_chunk = new Chunk;
            new_chunk->ChunkRelPos = {x, y};
            new_chunk->ChunkTilePos = {x * CHUNK_WIDTH, y * CHUNK_HEIGHT};

            GenerateNoise(noise_map, 0, CHUNK_WIDTH, 4);
            GenerateTerrain(noise_map, {CHUNK_WIDTH, CHUNK_HEIGHT}, new_chunk->Data);

            s.chunks.push_back(new_chunk);
        }
    }
}

void GameUpdate(GameState &s) {
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        vec2 mouse_delta = GetMouseDelta();
        s.screen_to_origin = Vector2Add(s.screen_to_origin, mouse_delta);
    }
}

void GameRender(GameState &s) {
    // Draw the terrain
    for (int k = 0; k < s.chunks.size(); k++) {
        Chunk *chunk = s.chunks[k];
        for (int i = 0; i < CHUNK_WIDTH; i++) {
            for (int j = 0; j < CHUNK_WIDTH; j++) {

                vec2 tile_pos = {float(j + chunk->ChunkTilePos.x) , float(-i - 1 + chunk->ChunkTilePos.y)}; // flipped y axis

                if (chunk->Data[i * CHUNK_WIDTH + j] ==  1) {
                    DrawRectangle((tile_pos.x * TILE_SIZE) + s.screen_to_origin.x, ((tile_pos.y * TILE_SIZE) + s.screen_to_origin.y), TILE_SIZE, TILE_SIZE, GREEN);
                }
                if (chunk->Data[i * CHUNK_WIDTH + j] ==  2) {
                    DrawRectangle((tile_pos.x * TILE_SIZE) + s.screen_to_origin.x, ((tile_pos.y * TILE_SIZE) + s.screen_to_origin.y), TILE_SIZE, TILE_SIZE, GRAY);
                }
            }
        }

    }
}

void GameExit(GameState &s) {
    for (Chunk *chunk : s.chunks) {
        delete chunk;
    }
}

static void GenerateTerrain(float *noise, vec2 size, int *terrain_map) {
    for (int y = 0; y < size.y; y++) {
        for (int x = 0; x < size.x; x++) {
            int height = (noise[x] * 5);

            if (y == height) { // grass at the top
                terrain_map[y * int(size.x) + x] = 1;
            }
            else if (y < height) { // stone below
                terrain_map[y * int(size.x) + x] = 2;
            }
        }
    }
}

// @param position[in] position in noise map (WIP)
// @param sample_distance[in] distance between each pseudo random value
static void GenerateNoise(float *noise, float position, int size, int sample_distance) {
    // basic noise gen
    float seed = 89378;

    std::srand(seed);
    for (int i = 0; i < size / sample_distance; i++) {
        float num = float(std::rand() % 100) / 99;
        noise[i * sample_distance] = num;
    }

    for (int i = 0; i < size; i++) {
        if (i % sample_distance == 0) continue; // don't edit the original random values
        int bi = (i / sample_distance) * sample_distance;

        noise[i] = Lerp(noise[bi], noise[bi + sample_distance], float(i - bi) / float(sample_distance)); // lerp between the two points
    }
}

// @param pos[in] will be postion relative to the origin
// @return  will be position in tiles
vec2 GetTilePosition(vec2 pos) {
    return { floor(pos.x / TILE_SIZE), floor(pos.y / TILE_SIZE) };
}

