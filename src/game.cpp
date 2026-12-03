#include <cmath>
#include <cstdlib>
#include <raylib.h>
#include "game.hpp"

static i32 terrain[100*100] = {0};
static f32 dirt_noise[CHUNK_WIDTH] = {0};
static f32 stone_noise[CHUNK_WIDTH] = {0};

static void GenerateTerrain(Chunk *chunk);
static void GenerateNoise(float *noise, float position, int size, int sample_distance, int seed);

bool IsRelChunkPosInBounds(vec2 pos);

void GameInit(GameState &s) {
    s.screen_center = { (s.WindowWidth / 2) - s.screen_to_origin.x, -(s.WindowHeight / 2) + s.screen_to_origin.y };
    s.chunk_screen_center = {floor(s.screen_center.x / (CHUNK_WIDTH * TILE_SIZE)), floor(s.screen_center.y / (CHUNK_HEIGHT * TILE_SIZE))};

    vec2 chunk_start = Vector2Subtract(s.chunk_screen_center, { HALF_WORLD_WIDTH, HALF_WORLD_HEIGHT });

    for (int i = 0; i < WORLD_HEIGHT; i++) {
        for (int j = 0; j < WORLD_WIDTH; j++) {
            float x = j + float(chunk_start.x), y = i + float(chunk_start.y);

            Chunk *new_chunk = new Chunk;
            new_chunk->ChunkPos = {x, y};
            new_chunk->ChunkTilePos = {x * CHUNK_WIDTH, y * CHUNK_HEIGHT};

            GenerateTerrain(new_chunk);

            s.chunks[i * WORLD_WIDTH + j] = new_chunk;
        }
    }
}

void GameUpdate(GameState &s) {
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        vec2 mouse_delta = GetMouseDelta();
        s.screen_to_origin = Vector2Add(s.screen_to_origin, mouse_delta);
    }

    s.screen_center = { (s.WindowWidth / 2) - s.screen_to_origin.x, -(s.WindowHeight / 2) + s.screen_to_origin.y };

    vec2 center_chunk_position = {floor(s.screen_center.x / (CHUNK_WIDTH * TILE_SIZE)), floor(s.screen_center.y / (CHUNK_HEIGHT * TILE_SIZE))};

    if (!Vector2Equals(center_chunk_position, s.chunk_screen_center)) {
        vec2 new_first_chunk = Vector2Subtract(center_chunk_position, { HALF_WORLD_WIDTH, HALF_WORLD_HEIGHT });

        std::array<Chunk *, WORLD_WIDTH * WORLD_HEIGHT> old_chunks(s.chunks);
        s.chunks.fill(nullptr);

        for (int i = 0; i < old_chunks.size(); i++) {
            Chunk *chunk = old_chunks[i];

            vec2 rel_chunk_pos = Vector2Subtract(chunk->ChunkPos, new_first_chunk);
            if (!IsRelChunkPosInBounds(rel_chunk_pos)) {
                delete chunk;
                old_chunks[i] = nullptr;
                s.chunks_freed++;
                continue;
            }

            int x = int(rel_chunk_pos.x), y = int(rel_chunk_pos.y);

            s.chunks[y * WORLD_WIDTH + x] = chunk;
        }

        for (int y = 0; y < WORLD_HEIGHT; y++) {
            for (int x = 0; x < WORLD_WIDTH; x++) {
                Chunk *chunk = s.chunks[y * WORLD_WIDTH + x];
                if (chunk) continue;
                chunk = new Chunk;
                s.chunks_allocated++;

                chunk->ChunkPos = Vector2Add(new_first_chunk, {float(x), float(y)});
                chunk->ChunkTilePos = {chunk->ChunkPos.x * CHUNK_WIDTH, chunk->ChunkPos.y * CHUNK_HEIGHT};

                GenerateTerrain(chunk);

                s.chunks[y * WORLD_WIDTH + x] = chunk;
            }
        }
    }
    s.chunk_screen_center = center_chunk_position;
}

void GameRender(GameState &s) {
    // Draw the terrain
    for (int k = 0; k < s.chunks.size(); k++) {
        Chunk *chunk = s.chunks[k];
        for (int i = 0; i < CHUNK_WIDTH; i++) {
            for (int j = 0; j < CHUNK_WIDTH; j++) {

                vec2 tile_pos = {float(j + chunk->ChunkTilePos.x) , float(i + chunk->ChunkTilePos.y)}; // flipped y axis

                int screen_x = (tile_pos.x * TILE_SIZE) + s.screen_to_origin.x;
                int screen_y = -(tile_pos.y * TILE_SIZE) + s.screen_to_origin.y - TILE_SIZE;

                if (chunk->Data[i * CHUNK_WIDTH + j] ==  1) {
                    DrawRectangle(screen_x, screen_y, TILE_SIZE, TILE_SIZE, GREEN);
                }
                else if (chunk->Data[i * CHUNK_WIDTH + j] ==  2) {
                    DrawRectangle(screen_x, screen_y, TILE_SIZE, TILE_SIZE, BROWN);
                }
                else if (chunk->Data[i * CHUNK_WIDTH + j] ==  3) {
                    DrawRectangle(screen_x, screen_y, TILE_SIZE, TILE_SIZE, GRAY);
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

static void GenerateTerrain(Chunk *chunk) {
    GenerateNoise(dirt_noise, chunk->ChunkPos.x, CHUNK_WIDTH, 4, 758947);
    GenerateNoise(stone_noise, chunk->ChunkPos.x, CHUNK_WIDTH, 4, 329578);

    for (int y = 0; y < CHUNK_HEIGHT; y++) {
        for (int x = 0; x < CHUNK_WIDTH; x++) {
            int dirt_height = (dirt_noise[x] * 10);
            int stone_height = (stone_noise[x] * 6 - 8);

            int world_x = x + chunk->ChunkTilePos.x;
            int world_y = y + chunk->ChunkTilePos.y;

            if (world_y == dirt_height) { // grass at the top
                chunk->Data[y * CHUNK_WIDTH + x] = 1;
            }
            if (world_y < dirt_height) { // dirt below
                chunk->Data[y * CHUNK_WIDTH + x] = 2;
            }
            if (world_y < stone_height) {
                chunk->Data[y * CHUNK_WIDTH + x] = 3;
            }
        }
    }
}

// @param position[in] position in noise map (WIP)
// @param sample_distance[in] distance between each pseudo random value
static void GenerateNoise(float *noise, float position, int size, int sample_distance, int seed) {
    // basic noise gen
    float full_seed = seed + int(position);

    std::srand(full_seed);
    for (int i = 0; i < size / sample_distance; i++) {
        float num = (float(std::rand() % 100) / 99) - 0.5;
        num *= 2;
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

bool IsRelChunkPosInBounds(vec2 pos) {
    return (pos.x >= 0 && pos.x < WORLD_WIDTH &&
            pos.y >= 0 && pos.y < WORLD_HEIGHT);
}
