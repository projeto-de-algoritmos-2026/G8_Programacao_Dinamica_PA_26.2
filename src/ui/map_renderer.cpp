#include "ui/map_renderer.hpp"
#include <string>

namespace ev_router::ui {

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
        constexpr int box_width = 370;
        constexpr int box_height = 120;
        constexpr int padding = 14;

        DrawRectangle(box_x, box_y, box_width, box_height, Fade(RAYWHITE, 0.92f));
        DrawRectangleLines(box_x, box_y, box_width, box_height, { 173, 181, 189, 255 });

        DrawText("EV Router - Simulador de Rotas", box_x + padding, box_y + padding, 18, node_border_color_);
        DrawText("Otimizacao energetica em terrenos", box_x + padding, box_y + padding + 26, 15, DARKGRAY);
        DrawText("planos, subidas e descidas (regeneracao).", box_x + padding, box_y + padding + 44, 15, DARKGRAY);

        const Vector2 sample_pos = {
            static_cast<float>(box_x + padding + 8),
            static_cast<float>(box_y + padding + 80)
        };
        DrawCircleV(sample_pos, 9.0f, node_border_color_);
        DrawCircleV(sample_pos, 7.0f, node_fill_color_);
        DrawText("Ponto / Cidade (ID interno + Nome)", box_x + padding + 24, box_y + padding + 73, 14, name_text_color_);
    }

} // namespace ev_router::ui