#include <iostream>
#include <raylib.h>

int main(void) {
    std::cout << "Hello World" << std::endl;

    InitWindow(480, 360, "Variland");

    while (!WindowShouldClose()){
        BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawText("Test window", 100, 100, 20, BLACK);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
