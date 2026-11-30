#include <raylib.h>
#include "core/graph.hpp"

int main() {
    ev_router::core::Graph graph;

    InitWindow(1280, 720, "EV Route Planner - Bellman-Ford");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Setup inicial concluido!", 20, 20, 20, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}