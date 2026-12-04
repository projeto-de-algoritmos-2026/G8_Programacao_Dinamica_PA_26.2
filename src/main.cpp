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
        ClearBackground({ 15, 20, 30, 255 });

        renderer.render_edges(graph);
        renderer.render_nodes(graph);
        renderer.render_legend();

        const char* header_text = "[Validacao Core - Bellman-Ford] (Tecla 1: Serra | Tecla 2: Ciclo Negativo)";
        const int padding = 14;
        const int hud_w = MeasureText(header_text, 14) + padding * 2;
        constexpr int hud_h = 100;
        const int hud_x = GetScreenWidth() - hud_w - 20;
        constexpr int hud_y = 20;

        DrawRectangle(hud_x, hud_y, hud_w, hud_h, { 22, 27, 38, 235 });
        DrawRectangleLines(hud_x, hud_y, hud_w, hud_h, { 51, 65, 85, 255 });

        DrawText(header_text, hud_x + padding, hud_y + 10, 14, { 96, 165, 250, 255 });
        DrawText(
                path_str.c_str(),
                hud_x + padding, hud_y + 32, 15,
                route.has_negative_cycle ? Color{ 248, 113, 113, 255 } : Color{ 226, 232, 240, 255 }
        );
        DrawText(
            TextFormat("Custo: %.1f kWh | Bateria Final: %.1f / 50.0 kWh", route.total_energy_cost, route.final_battery),
            hud_x + padding, hud_y + 54, 15, { 203, 213, 225, 255 }
        );
        DrawText(
            route.has_negative_cycle ? "Status Topologico: CICLO NEGATIVO DETECTADO" : "Status Topologico: Grafo Valido (Sem ciclos negativos)",
            hud_x + padding, hud_y + 76, 15,
            route.has_negative_cycle ? Color{ 248, 113, 113, 255 } : Color{ 52, 211, 153, 255 }
        );

        EndDrawing();
    }

    CloseWindow();
    return 0;
}