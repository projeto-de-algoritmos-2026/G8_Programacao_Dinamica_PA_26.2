#include <raylib.h>
#include <string>
#include "core/graph.hpp"
#include "core/bellman_ford.hpp"
#include "ui/map_renderer.hpp"

int main() {
    constexpr int screen_width = 1280;
    constexpr int screen_height = 720;

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screen_width, screen_height, "EV Router Planner - Bellman Ford");
    SetTargetFPS(60);

    ev_router::core::Graph graph;
    graph.load_mountain_preset();
    int end_node = 5;

    ev_router::ui::MapRenderer renderer;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ONE)) {
            graph.load_mountain_preset();
            end_node = 5;
        }
        if (IsKeyPressed(KEY_TWO)) {
            graph.load_negative_cycle_preset();
            end_node = 4;
        }

        auto route = ev_router::core::find_optimal_ev_route(graph, 0, end_node, 30.0f, 50.0f);

        std::string path_str = "Rota (0 -> " + std::to_string(end_node) + "): ";
        if (route.has_negative_cycle) {
            path_str += "BLOQUEADA (Ciclo Negativo no grafo atual!)";
        } else {
            for (size_t i = 0; i < route.path.size(); ++i) {
                path_str += std::to_string(route.path[i]);
                if (i + 1 < route.path.size()) path_str += " -> ";
            }
        }

        BeginDrawing();
        ClearBackground({ 241, 243, 245, 255 });

        renderer.render_nodes(graph);
        renderer.render_legend();

        DrawText("[Validacao Core - Bellman-Ford] (Tecla 1: Serra | Tecla 2: Ciclo Negativo)", 20, 605, 16, { 24, 100, 171, 255 });
        DrawText(path_str.c_str(), 20, 628, 15, route.has_negative_cycle ? RED : DARKGRAY);
        DrawText(
            TextFormat("Custo: %.1f kWh | Bateria Final: %.1f / 50.0 kWh", route.total_energy_cost, route.final_battery),
            20, 648, 15, DARKGRAY
        );
        DrawText(
            route.has_negative_cycle ? "Status Topologico: CICLO NEGATIVO DETECTADO" : "Status Topologico: Grafo Valido (Sem ciclos negativos)",
            20, 668, 15, route.has_negative_cycle ? RED : DARKGREEN
        );

        EndDrawing();
    }

    CloseWindow();
    return 0;
}