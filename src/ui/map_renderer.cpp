#include "ui/map_renderer.hpp"
#include <cmath>
#include <cstdio>
#include <string>

namespace ev_router::ui {

    void MapRenderer::render_edges(const core::Graph& graph) const {
        for (const auto& edge : graph.edges) {
            const core::Node* from_node = find_node_by_id(graph, edge.from);
            const core::Node* to_node = find_node_by_id(graph, edge.to);

            if (from_node != nullptr && to_node != nullptr && from_node->id != to_node->id) {
                draw_single_edge(*from_node, *to_node, edge.energy_cost);
            }
        }
    }

    void MapRenderer::draw_single_edge(const core::Node& from_node, const core::Node& to_node, float energy_cost) const {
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
            p1.x + dir.x * total_radius + offset.x,
            p1.y + dir.y * total_radius + offset.y
        };
        const Vector2 end = {
            p2.x - dir.x * (total_radius + 2.0f) + offset.x,
            p2.y - dir.y * (total_radius + 2.0f) + offset.y
        };

        const Color edge_color = get_edge_color(energy_cost);

        DrawLineEx(start, end, EDGE_THICKNESS, edge_color);

        const float base_angle = std::atan2(dir.y, dir.x);
        const float spread = ARROW_ANGLE_DEG * DEG2RAD;

        const Vector2 arrow_left = {
            end.x - ARROW_LENGTH * std::cos(base_angle - spread),
            end.y - ARROW_LENGTH * std::sin(base_angle - spread)
        };
        const Vector2 arrow_right = {
            end.x - ARROW_LENGTH * std::cos(base_angle + spread),
            end.y - ARROW_LENGTH * std::sin(base_angle + spread)
        };

        DrawTriangle(end, arrow_left, arrow_right, edge_color);

        char label_buf[32];
        std::snprintf(label_buf, sizeof(label_buf), "%+.1f kWh", energy_cost);

        const float along_factor = 0.56f;
        const float lateral_label_offset = 14.0f;

        const Vector2 mid = {
            start.x + (end.x - start.x) * along_factor + perp.x * lateral_label_offset,
            start.y + (end.y - start.y) * along_factor + perp.y * lateral_label_offset
        };

        const int text_width = MeasureText(label_buf, EDGE_FONT_SIZE);
        const int label_x = static_cast<int>(mid.x - text_width * 0.5f);
        const int label_y = static_cast<int>(mid.y - EDGE_FONT_SIZE * 0.5f);

        const Color pill_bg = { 20, 25, 35, 225 };
        DrawRectangle(label_x - 5, label_y - 2, text_width + 10, EDGE_FONT_SIZE + 4, pill_bg);
        DrawRectangleLines(label_x - 5, label_y - 2, text_width + 10, EDGE_FONT_SIZE + 4, Fade(edge_color, 0.7f));
        DrawText(label_buf, label_x, label_y, EDGE_FONT_SIZE, edge_color);
    }

    Color MapRenderer::get_edge_color(float energy_cost) const {
        if (energy_cost < 0.0f) {
           return { 52, 211, 153, 255 };  // Verde esmeralda (destaque no escuro)
        }
        if (energy_cost <= 5.0f) {
            return { 148, 163, 184, 255 }; // Cinza ardósia claro (visível e neutro)
        }
        return { 248, 113, 113, 255 };     // Vermelho coral (subida íngreme)
    }

    const core::Node* MapRenderer::find_node_by_id(const core::Graph& graph, int id) const {
        for (const auto& node : graph.nodes) {
            if (node.id == id) {
                return &node;
            }
        }
        return nullptr;
    }

    void MapRenderer::render_nodes(const core::Graph& graph) const {
        for (const auto& node : graph.nodes) {
            draw_single_node(node);
        }
    }

    void MapRenderer::draw_single_node(const core::Node& node) const {
        const Vector2 center = { node.x, node.y };

        DrawCircleV(center, NODE_RADIUS + BORDER_THICKNESS, node_border_color_);
        DrawCircleV(center, NODE_RADIUS, node_fill_color_);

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
        constexpr int box_x = 20;
        constexpr int box_y = 20;
        constexpr int box_width = 380;
        constexpr int box_height = 195;
        constexpr int padding = 14;

        DrawRectangle(box_x, box_y, box_width, box_height, Fade({ 22, 27, 38, 235 }, 0.92f));
        DrawRectangleLines(box_x, box_y, box_width, box_height, { 51, 65, 85, 255 });

        DrawText("EV Router - Simulador de Rotas", box_x + padding, box_y + padding, 18, node_border_color_);
        DrawText("Otimizacao energetica em terrenos", box_x + padding, box_y + padding + 26, 15, DARKGRAY);
        DrawText("planos, subidas e descidas (regeneracao).", box_x + padding, box_y + padding + 44, 15, DARKGRAY);

        const Vector2 sample_pos = {
            static_cast<float>(box_x + padding + 8),
            static_cast<float>(box_y + padding + 78)
        };
        DrawCircleV(sample_pos, 9.0f, node_border_color_);
        DrawCircleV(sample_pos, 7.0f, node_fill_color_);
        DrawText("Ponto / Cidade (ID + Nome)", box_x + padding + 24, box_y + padding + 71, 14, name_text_color_);

        DrawLineEx({ (float)box_x + padding, (float)box_y + padding + 105 },
                   { (float)box_x + padding + 18, (float)box_y + padding + 105 }, 3.0f, GREEN);
        DrawText("Descida regenerativa (< 0 kWh)", box_x + padding + 24, box_y + padding + 98, 14, name_text_color_);

        DrawLineEx({ (float)box_x + padding, (float)box_y + padding + 128 },
                   { (float)box_x + padding + 18, (float)box_y + padding + 128 }, 3.0f, LIGHTGRAY);
        DrawText("Trecho plano (0 a 5 kWh)", box_x + padding + 24, box_y + padding + 121, 14, name_text_color_);

        DrawLineEx({ (float)box_x + padding, (float)box_y + padding + 151 },
                   { (float)box_x + padding + 18, (float)box_y + padding + 151 }, 3.0f, MAROON);
        DrawText("Subida ingreme (> 5 kWh)", box_x + padding + 24, box_y + padding + 144, 14, name_text_color_);
    }

} // namespace ev_router::ui