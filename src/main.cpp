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

    int start_node_id = 0;
    int end_node_id = graph.nodes.empty() ? 0 : graph.nodes.back().id;
    constexpr float initial_battery = 30.0f; 
    constexpr float max_battery = 50.0f;

    auto result = ev_router::core::find_optimal_ev_route(
        graph, start_node_id, end_node_id, initial_battery, max_battery
    );
    bool route_dirty = false;

    ev_router::ui::MapRenderer renderer;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) {
            graph.load_mountain_preset();
            start_node_id = 0;
            end_node_id = graph.nodes.empty() ? 0 : graph.nodes.back().id;
            route_dirty = true;
        } else if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) {
            graph.load_negative_cycle_preset();
            start_node_id = 0;
            end_node_id = graph.nodes.empty() ? 0 : graph.nodes.back().id;
            route_dirty = true;
        }

        const Vector2 mouse_pos = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            const int clicked_id = renderer.get_node_at_position(graph, mouse_pos);
            if (clicked_id != -1 && clicked_id != start_node_id) {
                start_node_id = clicked_id;
                route_dirty = true;
            }
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            const int clicked_id = renderer.get_node_at_position(graph, mouse_pos);
            if (clicked_id != -1 && clicked_id != end_node_id) {
                end_node_id = clicked_id;
                route_dirty = true;
            }
        }

        if (route_dirty) {
            result = ev_router::core::find_optimal_ev_route(
                graph, start_node_id, end_node_id, initial_battery, max_battery
            );
            route_dirty = false;
        }

        std::string path_str = "Rota (" + std::to_string(start_node_id) + " -> " + std::to_string(end_node_id) + "): ";
        if (result.has_negative_cycle) {
            path_str += "Indefinida (Ciclo Negativo)";
        } else if (!result.reachable || result.path.empty()) {
            path_str += "Destino inalcancavel";
        } else {
            for (size_t i = 0; i < result.path.size(); ++i) {
                path_str += std::to_string(result.path[i]);
                if (i + 1 < result.path.size()) {
                    path_str += " -> ";
                }
            }
        }

        const char* status_text = "Status Topologico: Grafo Valido (Sem ciclos negativos)";
        Color status_color = { 52, 211, 153, 255 }; // Verde esmeralda

        if (result.has_negative_cycle) {
            status_text = "Status Topologico: CICLO NEGATIVO DETECTADO";
            status_color = { 248, 113, 113, 255 }; // Vermelho coral
        } else if (!result.reachable) {
            status_text = "Status Topologico: Sem caminho disponivel entre os nos";
            status_color = { 251, 191, 36, 255 };  // Âmbar
        } else if (result.battery_depleted) {
            status_text = "Alerta Energetico: BATERIA ESGOTADA NO PERCURSO!";
            status_color = { 248, 113, 113, 255 }; // Vermelho coral
        }

        BeginDrawing();
        ClearBackground({ 15, 20, 30, 255 });

        const std::vector<int> empty_path;
        renderer.render_edges(graph, (result.has_negative_cycle || !result.reachable) ? empty_path : result.path);
        renderer.render_nodes(graph, start_node_id, end_node_id);
        renderer.render_legend();

        const char* header_text = "[Validacao Core - Bellman-Ford] (Tecla 1: Serra | Tecla 2: Ciclo Negativo)";
        const int padding = 14;
        const int hud_w = MeasureText(header_text, 14) + padding * 2;
        const int hud_h = 100;
        const int hud_x = GetScreenWidth() - hud_w - 20;
        const int hud_y = 20;

        DrawRectangle(hud_x, hud_y, hud_w, hud_h, { 22, 27, 38, 235 });
        DrawRectangleLines(hud_x, hud_y, hud_w, hud_h, { 51, 65, 85, 255 });

        DrawText(header_text, hud_x + padding, hud_y + 10, 14, { 96, 165, 250, 255 });
        DrawText(
            path_str.c_str(),
            hud_x + padding, hud_y + 32, 15,
            (result.has_negative_cycle || !result.reachable) ? Color{ 248, 113, 113, 255 } : GOLD
        );
        DrawText(
            result.reachable
                ? TextFormat("Custo: %.1f kWh | Bateria Final: %.1f / %.1f kWh", result.total_energy_cost, result.final_battery, max_battery)
                : "Custo: --- | Bateria Final: ---",
            hud_x + padding, hud_y + 54, 15, { 203, 213, 225, 255 }
        );
        DrawText(status_text, hud_x + padding, hud_y + 76, 15, status_color);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}