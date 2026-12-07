#include <algorithm>
#include <raylib.h>
#include <vector>
#include "core/bellman_ford.hpp"
#include "core/graph.hpp"
#include "ui/hud_renderer.hpp"
#include "ui/map_renderer.hpp"

int main() {
    constexpr int screen_width = 1280;
    constexpr int screen_height = 720;

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screen_width, screen_height, "EV Router Planner - Bellman Ford");
    SetTargetFPS(60);

    ev_router::core::Graph graph;
    graph.load_valid_mountain_preset();

    int start_node_id = 0;
    int end_node_id = graph.nodes.empty() ? 0 : graph.nodes.back().id;
    float initial_battery = 30.0f;
    constexpr float max_battery = 50.0f;

    auto result = ev_router::core::find_optimal_ev_route(
        graph, start_node_id, end_node_id, initial_battery, max_battery
    );
    bool route_dirty = false;

    ev_router::ui::MapRenderer renderer;
    ev_router::ui::HudRenderer hud;

    while (!WindowShouldClose()) {
        const bool shift_down = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

        if (shift_down && IsKeyPressed(KEY_R)) {
            graph.load_valid_mountain_preset();
            start_node_id = 0;
            end_node_id = graph.nodes.empty() ? 0 : graph.nodes.back().id;
            route_dirty = true;
        } else if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1) || IsKeyPressed(KEY_R)) {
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

        if (IsKeyPressed(KEY_UP)) {
            initial_battery = std::min(max_battery, initial_battery + 2.0f);
            route_dirty = true;
        } else if (IsKeyPressed(KEY_DOWN)) {
            initial_battery = std::max(2.0f, initial_battery - 2.0f);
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

        BeginDrawing();
        ClearBackground({ 15, 20, 30, 255 });

        const std::vector<int> empty_path;
        renderer.render_edges(graph, (result.has_negative_cycle || !result.reachable) ? empty_path : result.path);
        renderer.render_nodes(graph, start_node_id, end_node_id);
        renderer.render_legend();

        hud.render_sidebar(graph, start_node_id, end_node_id, initial_battery, max_battery, result);
        hud.render_alerts(result, screen_width);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}