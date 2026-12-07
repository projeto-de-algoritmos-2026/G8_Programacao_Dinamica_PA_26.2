#include "ui/map_renderer.hpp"
#include <cmath>
#include <cstdio>
#include <string>

namespace ev_router::ui {

    int MapRenderer::get_node_at_position(const core::Graph& graph, Vector2 mouse_pos) const {
        for (const auto& node : graph.nodes) {
            if (CheckCollisionPointCircle(mouse_pos, { node.x, node.y }, NODE_RADIUS + BORDER_THICKNESS)) {
                return node.id;
            }
        }
        return -1;
    }

    bool MapRenderer::is_edge_in_path(int from, int to, const std::vector<int>& path) const {
        if (path.size() < 2) {
            return false;
        }
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            if (path[i] == from && path[i + 1] == to) {
                return true;
            }
        }
        return false;
    }

    void MapRenderer::render_edges(const core::Graph& graph, const std::vector<int>& highlighted_path) const {
        for (const auto& edge : graph.edges) {
            if (is_edge_in_path(edge.from, edge.to, highlighted_path)) {
                continue;
            }
            const core::Node* from_node = find_node_by_id(graph, edge.from);
            const core::Node* to_node = find_node_by_id(graph, edge.to);
            if (from_node && to_node && from_node->id != to_node->id) {
                draw_single_edge(*from_node, *to_node, edge.energy_cost, false);
            }
        }

        for (const auto& edge : graph.edges) {
            if (!is_edge_in_path(edge.from, edge.to, highlighted_path)) {
                continue;
            }
            const core::Node* from_node = find_node_by_id(graph, edge.from);
            const core::Node* to_node = find_node_by_id(graph, edge.to);
            if (from_node && to_node && from_node->id != to_node->id) {
                draw_single_edge(*from_node, *to_node, edge.energy_cost, true);
            }
        }
    }

    void MapRenderer::draw_single_edge(const core::Node& from_node, const core::Node& to_node, float energy_cost, bool is_highlighted) const {
        const Vector2 p1 = { from_node.x, from_node.y };
        const Vector2 p2 = { to_node.x, to_node.y };

        const float dx = p2.x - p1.x;
        const float dy = p2.y - p1.y;
        const float length = std::hypot(dx, dy);

        if (length < 1e-4f) {
            return;
        }

        const Vector2 dir = { dx / length, dy / length };
        const Vector2 perp = { -dir.y, dir.x };
        const Vector2 offset = { perp.x * EDGE_LATERAL_OFFSET, perp.y * EDGE_LATERAL_OFFSET };

        const float total_radius = NODE_RADIUS + BORDER_THICKNESS;
        const Vector2 start = {
            p1.x + dir.x * (total_radius + 3.0f) + offset.x,
            p1.y + dir.y * (total_radius + 3.0f) + offset.y
        };
        const Vector2 end = {
            p2.x - dir.x * (total_radius + 5.0f) + offset.x,
            p2.y - dir.y * (total_radius + 5.0f) + offset.y
        };

        const Color edge_color = is_highlighted ? GOLD : get_edge_color(energy_cost);
        const float thickness = is_highlighted ? HIGHLIGHT_EDGE_THICKNESS : EDGE_THICKNESS;
        const float arrow_len = is_highlighted ? HIGHLIGHT_ARROW_LENGTH + 2.0f : ARROW_LENGTH + 2.0f;

        const float base_angle = std::atan2(dir.y, dir.x);
        const float spread = ARROW_ANGLE_DEG * DEG2RAD;

        const Vector2 line_end = {
            end.x - dir.x * (arrow_len * 0.65f),
            end.y - dir.y * (arrow_len * 0.65f)
        };

        if (is_highlighted) {
            DrawLineEx(start, line_end, thickness + 3.0f, Fade(GOLD, 0.25f));
        }

        DrawLineEx(start, line_end, thickness, edge_color);

        const Vector2 arrow_left = {
            end.x - arrow_len * std::cos(base_angle - spread),
            end.y - arrow_len * std::sin(base_angle - spread)
        };
        const Vector2 arrow_right = {
            end.x - arrow_len * std::cos(base_angle + spread),
            end.y - arrow_len * std::sin(base_angle + spread)
        };

        DrawTriangle(end, arrow_right, arrow_left, edge_color);

        const Vector2 shaft_tip = {
            start.x + (end.x - start.x) * 0.28f,
            start.y + (end.y - start.y) * 0.28f
        };
        const float mid_arrow_len = arrow_len * 0.72f;
        const Vector2 mid_left = {
            shaft_tip.x - mid_arrow_len * std::cos(base_angle - spread),
            shaft_tip.y - mid_arrow_len * std::sin(base_angle - spread)
        };
        const Vector2 mid_right = {
            shaft_tip.x - mid_arrow_len * std::cos(base_angle + spread),
            shaft_tip.y - mid_arrow_len * std::sin(base_angle + spread)
        };
        DrawTriangle(shaft_tip, mid_right, mid_left, edge_color);

        char label_buf[32];
        std::snprintf(label_buf, sizeof(label_buf), "%+.1f kWh", energy_cost);

        const float along_factor = 0.58f;
        const float lateral_label_offset = 15.0f;

        const Vector2 mid = {
            start.x + (end.x - start.x) * along_factor + perp.x * lateral_label_offset,
            start.y + (end.y - start.y) * along_factor + perp.y * lateral_label_offset
        };

        const int text_width = MeasureText(label_buf, EDGE_FONT_SIZE);
        const int label_x = static_cast<int>(mid.x - text_width * 0.5f);
        const int label_y = static_cast<int>(mid.y - EDGE_FONT_SIZE * 0.5f);

        const Color pill_bg = { 20, 25, 35, 235 };
        DrawRectangle(label_x - 5, label_y - 2, text_width + 10, EDGE_FONT_SIZE + 4, pill_bg);
        DrawRectangleLines(label_x - 5, label_y - 2, text_width + 10, EDGE_FONT_SIZE + 4, Fade(edge_color, is_highlighted ? 0.95f : 0.7f));
        DrawText(label_buf, label_x, label_y, EDGE_FONT_SIZE, edge_color);
    }

    Color MapRenderer::get_edge_color(float energy_cost) const {
        if (energy_cost < 0.0f) {
            return { 52, 211, 153, 255 };
        }
        if (energy_cost <= 5.0f) {
            return { 148, 163, 184, 255 };
        }
        return { 248, 113, 113, 255 };
    }

    const core::Node* MapRenderer::find_node_by_id(const core::Graph& graph, int id) const {
        for (const auto& node : graph.nodes) {
            if (node.id == id) {
                return &node;
            }
        }
        return nullptr;
    }

    void MapRenderer::render_nodes(const core::Graph& graph, int start_node_id, int end_node_id) const {
        for (const auto& node : graph.nodes) {
            const bool is_start = (node.id == start_node_id);
            const bool is_end = (node.id == end_node_id);
            draw_single_node(node, is_start, is_end);
        }
    }

    void MapRenderer::draw_single_node(const core::Node& node, bool is_start, bool is_end) const {
        const Vector2 center = { node.x, node.y };

        Color fill = node_fill_color_;
        Color border = node_border_color_;

        if (is_start) {
            fill = start_fill_color_;
            border = start_border_color_;
        } else if (is_end) {
            fill = end_fill_color_;
            border = end_border_color_;
        }

        if (is_start || is_end) {
            DrawCircleV(center, NODE_RADIUS + BORDER_THICKNESS + 4.0f, Fade(border, 0.30f));
        }

        DrawCircleV(center, NODE_RADIUS + BORDER_THICKNESS, border);
        DrawCircleV(center, NODE_RADIUS, fill);

        const std::string id_str = std::to_string(node.id);
        const int id_width = MeasureText(id_str.c_str(), ID_FONT_SIZE);
        DrawText(
            id_str.c_str(),
            static_cast<int>(center.x - id_width / 2.0f),
            static_cast<int>(center.y - ID_FONT_SIZE / 2.0f),
            ID_FONT_SIZE,
            id_text_color_
        );

        const int name_width = MeasureText(node.name.c_str(), NAME_FONT_SIZE);
        DrawText(
            node.name.c_str(),
            static_cast<int>(center.x - name_width / 2.0f),
            static_cast<int>(center.y + NODE_RADIUS + BORDER_THICKNESS + 5.0f),
            NAME_FONT_SIZE,
            name_text_color_
        );
    }

    void MapRenderer::render_legend() const {
        constexpr int margin = 20;
        constexpr int box_h = 74;
        const int box_x = margin;
        const int box_y = GetScreenHeight() - box_h - margin;
        const int box_w = GetScreenWidth() - margin * 2;
        constexpr int padding = 14;

        DrawRectangle(box_x, box_y, box_w, box_h, { 22, 27, 38, 235 });
        DrawRectangleLines(box_x, box_y, box_w, box_h, { 51, 65, 85, 255 });

        DrawText("EV Router Planner - Bellman-Ford", box_x + padding, box_y + 12, 16, node_border_color_);
        const char* controls = "Clique Esq/Dir: Origem/Destino  |  [Shift+R]: Aleatorio Valido  |  [1/R]: Aleatorio Livre  |  [2]: Ciclo Negativo";
        const int controls_w = MeasureText(controls, 14);
        DrawText(controls, box_x + box_w - controls_w - padding, box_y + 13, 14, { 203, 213, 225, 255 });

        const int row2_y = box_y + 44;
        int cur_x = box_x + padding;

        DrawCircleV({ (float)cur_x + 7, (float)row2_y + 7 }, 8.0f, start_border_color_);
        DrawCircleV({ (float)cur_x + 7, (float)row2_y + 7 }, 6.0f, start_fill_color_);
        DrawText("Origem", cur_x + 20, row2_y, 14, name_text_color_);
        cur_x += 95;

        DrawCircleV({ (float)cur_x + 7, (float)row2_y + 7 }, 8.0f, end_border_color_);
        DrawCircleV({ (float)cur_x + 7, (float)row2_y + 7 }, 6.0f, end_fill_color_);
        DrawText("Destino", cur_x + 20, row2_y, 14, name_text_color_);
        cur_x += 100;

        DrawLineEx({ (float)cur_x, (float)row2_y + 7 }, { (float)cur_x + 18, (float)row2_y + 7 }, 4.0f, GOLD);
        DrawText("Rota Otima", cur_x + 24, row2_y, 14, GOLD);
        cur_x += 130;

        DrawLineEx({ (float)cur_x, (float)row2_y + 7 }, { (float)cur_x + 18, (float)row2_y + 7 }, 3.0f, { 52, 211, 153, 255 });
        DrawText("Descida (< 0 kWh)", cur_x + 24, row2_y, 14, name_text_color_);
        cur_x += 215;

        DrawLineEx({ (float)cur_x, (float)row2_y + 7 }, { (float)cur_x + 18, (float)row2_y + 7 }, 3.0f, { 148, 163, 184, 255 });
        DrawText("Plano (0 a 5 kWh)", cur_x + 24, row2_y, 14, name_text_color_);
        cur_x += 185;

        DrawLineEx({ (float)cur_x, (float)row2_y + 7 }, { (float)cur_x + 18, (float)row2_y + 7 }, 3.0f, { 248, 113, 113, 255 });
        DrawText("Subida (> 5 kWh)", cur_x + 24, row2_y, 14, name_text_color_);
    }

}