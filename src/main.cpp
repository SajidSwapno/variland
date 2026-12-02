#include <iostream>
#include <raylib.h>
#include <raymath.h>
#include <cmath>

typedef Vector2 vec2;

inline constexpr int WINDOW_WIDTH = 1280;
inline constexpr int WINDOW_HEIGHT = 720;
inline constexpr int TILE_SIZE = 16;

static int terrain[100*100] = {0};
static float noise_map[100] = {0};

static vec2 screen_to_origin = {0, 0};

static vec2 GetTilePosition(vec2 pos);
static void RenderGrid2D(vec2 origin, Color color);
static void GenerateTerrain(float *noise, vec2 size, int *terrain_map);
static void GenerateNoise(float *noise, float position, vec2 size);

int main(void) {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Variland");

    GenerateNoise(noise_map, 0, {50, 20});
    GenerateTerrain(noise_map, {50, 50}, terrain);

    while (!WindowShouldClose()){
        BeginDrawing();

        ClearBackground(BLUE);

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            vec2 mouse_delta = GetMouseDelta();
            screen_to_origin = Vector2Add(screen_to_origin, mouse_delta);
        }

        //TODO: seperate all of these into seperate functions
        vec2 mouse_position = GetMousePosition();
        vec2 origin_mouse_position = Vector2Subtract(mouse_position, screen_to_origin);
        vec2 current_tile = GetTilePosition(origin_mouse_position);

        RenderGrid2D(screen_to_origin, WHITE);

        DrawRectangle((current_tile.x * TILE_SIZE) + screen_to_origin.x, (current_tile.y * TILE_SIZE) + screen_to_origin.y, TILE_SIZE, TILE_SIZE, RED);

        // Draw mouse pos
        char pos[20] = {0};
        snprintf(pos, 20, "Mouse: (%.0f, %.0f)", mouse_position.x, mouse_position.y);
        DrawText(pos, 50, 50, 20, BLACK);

        // Draw the terrain
        for (int i = 0; i < 50; i++) {
            for (int j = 0; j < 50; j++) {
                vec2 tile_pos = {float(j) , float(-i - 1)};

                if (terrain[i * 50 + j] ==  1) {
                    DrawRectangle((tile_pos.x * TILE_SIZE) + screen_to_origin.x, ((tile_pos.y * TILE_SIZE) + screen_to_origin.y), TILE_SIZE, TILE_SIZE, GREEN);
                }
                if (terrain[i * 50 + j] ==  2) {
                    DrawRectangle((tile_pos.x * TILE_SIZE) + screen_to_origin.x, ((tile_pos.y * TILE_SIZE) + screen_to_origin.y), TILE_SIZE, TILE_SIZE, GRAY);
                }
            }
        }

        DrawCircle(screen_to_origin.x, screen_to_origin.y, 5, RED);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}

// @param pos[in] will be postion relative to the origin
// @return  will be position in tiles
static vec2 GetTilePosition(vec2 pos) {
    return { floor(pos.x / TILE_SIZE), floor(pos.y / TILE_SIZE) };
}

// @param origin[in] is the position of the origin relative to the camera
static void RenderGrid2D(vec2 origin, Color color) {
    for (int i = int(origin.x) % TILE_SIZE; i <= (WINDOW_WIDTH + TILE_SIZE); i += TILE_SIZE) {
        DrawLine(i, 0, i, WINDOW_HEIGHT, color);
    }

    for (int i = int(origin.y) % TILE_SIZE; i <= (WINDOW_HEIGHT + TILE_SIZE); i += TILE_SIZE) {
        DrawLine(0, i, WINDOW_WIDTH, i, color);
    }
}

static void GenerateTerrain(float *noise, vec2 size, int *terrain_map) {
    for (int y = 0; y < size.y; y++) {
        for (int x = 0; x < size.x; x++) {
            int height = (noise[x] * 10);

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
