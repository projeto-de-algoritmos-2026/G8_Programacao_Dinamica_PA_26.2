#pragma once

#include "raylib.h"
#include "core/graph.hpp" 

namespace ev_router::ui {

    class MapRenderer {
    public:
        MapRenderer() = default;
        ~MapRenderer() = default;

        void render_edges(const core::Graph& graph) const;

        void render_nodes(const core::Graph& graph) const;

        void render_legend() const;

    private:
        static constexpr float NODE_RADIUS = 15.0f;
        static constexpr float BORDER_THICKNESS = 2.5f;
        static constexpr int ID_FONT_SIZE = 15;
        static constexpr int NAME_FONT_SIZE = 16;

        static constexpr float EDGE_THICKNESS = 2.5f; 
        static constexpr float EDGE_LATERAL_OFFSET = 6.0f;
        static constexpr float ARROW_LENGTH = 11.0f;
        static constexpr float ARROW_ANGLE_DEG =  26.0f;
        static constexpr int EDGE_FONT_SIZE = 13;

        const Color node_fill_color_ = { 37, 99, 235, 255 };     // Azul royal
        const Color node_border_color_ = { 147, 197, 253, 255 }; // Borda azul claro luminosa
        const Color id_text_color_ = WHITE;
        const Color name_text_color_ = { 241, 245, 249, 255 };   // Branco gelo 

        void draw_single_edge(const core::Node& from_node, const core::Node& to_node, float energy_cost) const;
        void draw_single_node(const core::Node& node) const;
        Color get_edge_color(float energy_cost) const;
        const core::Node* find_node_by_id(const core::Graph& graph, int id) const;
    };
} // namespace ev_router::ui