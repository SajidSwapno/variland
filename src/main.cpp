#include <cstdio>
#include <raylib.h>
#include "game.hpp"

inline constexpr int WINDOW_WIDTH = 1280;
inline constexpr int WINDOW_HEIGHT = 720;

static void RenderGrid2D(vec2 origin, Color color);

int main(void) {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Variland");

    GameState s;
    s.screen_to_origin = {int(WINDOW_WIDTH / 3), int(WINDOW_HEIGHT/ 2)};
    GameInit(s);

    while (!WindowShouldClose()){
        GameUpdate(s);

        BeginDrawing();
        ClearBackground(BLUE);

        //TODO: seperate all of these into seperate functions
        vec2 mouse_position = GetMousePosition();
        vec2 origin_mouse_position = Vector2Subtract(mouse_position, s.screen_to_origin);
        vec2 current_tile = GetTilePosition(origin_mouse_position);

        RenderGrid2D(s.screen_to_origin, {255, 255, 255, 100});

        GameRender(s);

        DrawRectangle((current_tile.x * TILE_SIZE) + s.screen_to_origin.x, (current_tile.y * TILE_SIZE) + s.screen_to_origin.y, TILE_SIZE, TILE_SIZE, RED);

        // Draw mouse pos
        char pos[20] = {0};
        snprintf(pos, 20, "Mouse: (%.0f, %.0f)", mouse_position.x, mouse_position.y);
        DrawText(pos, 50, 50, 20, BLACK);

        DrawCircle(s.screen_to_origin.x, s.screen_to_origin.y, 5, RED);

        EndDrawing();
    }

    GameExit(s);

    CloseWindow();

    return 0;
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
