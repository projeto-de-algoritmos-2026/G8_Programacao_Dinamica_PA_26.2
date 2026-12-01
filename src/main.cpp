#include <raylib.h>
#include "core/graph.hpp"
#include "ui/map_renderer.hpp"

int main() {
    constexpr int screen_width = 1280;
    constexpr int screen_height = 720;

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screen_width, screen_height, "EV Router Planner - Bellman Ford");
    SetTargetFPS(60);

    ev_router::core::Graph graph;
    graph.load_mountain_preset();

    if (graph.nodes.empty()) {
        graph.add_node(0, "Base Urbana", 220.0f, 520.0f);
        graph.add_node(1, "Posto Serra", 540.0f, 380.0f);
        graph.add_node(2, "Mirante Alto", 820.0f, 190.0f);
        graph.add_node(3, "Vale Verde", 1060.0f, 460.0f);
    }

    ev_router::ui::MapRenderer renderer;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground({ 241, 243, 245, 255 });

        renderer.render_nodes(graph);
        renderer.render_legend();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}