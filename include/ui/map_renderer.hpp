#pragma once

#include "raylib.h"
#include "core/graph.hpp" 
#include <vector>

namespace ev_router::ui {

    class MapRenderer {
    public:
        MapRenderer() = default;
        ~MapRenderer() = default;

        int get_node_at_position(const core::Graph& graph, Vector2 mouse_pos) const;

        void render_edges(const core::Graph& graph, const std::vector<int>& highlighted_path = {}) const;

        void render_nodes(const core::Graph& graph, int start_node_id = -1, int end_node_id = -1) const;

        void render_legend() const;

    private:
        static constexpr float NODE_RADIUS = 15.0f;
        static constexpr float BORDER_THICKNESS = 2.5f;
        static constexpr int ID_FONT_SIZE = 15;
        static constexpr int NAME_FONT_SIZE = 16;

        static constexpr float EDGE_THICKNESS = 2.5f;
        static constexpr float HIGHLIGHT_EDGE_THICKNESS = 4.0f;
        static constexpr float EDGE_LATERAL_OFFSET = 6.0f;
        static constexpr float ARROW_LENGTH = 11.0f;
        static constexpr float HIGHLIGHT_ARROW_LENGTH = 14.0f;
        static constexpr float ARROW_ANGLE_DEG = 26.0f;
        static constexpr int EDGE_FONT_SIZE = 13;

        const Color node_fill_color_ = { 37, 99, 235, 255 };       // Padrão (Azul royal)
        const Color node_border_color_ = { 147, 197, 253, 255 };
        
        const Color start_fill_color_ = { 6, 182, 212, 255 };      // Origem (Ciano vibrante)
        const Color start_border_color_ = { 165, 243, 252, 255 };

        const Color end_fill_color_ = { 217, 119, 6, 255 };        // Destino (Dourado / Âmbar)
        const Color end_border_color_ = GOLD;

        const Color id_text_color_ = WHITE;
        const Color name_text_color_ = { 241, 245, 249, 255 };   // Branco gelo 

        bool is_edge_in_path(int from, int to, const std::vector<int>& path) const;
        void draw_single_edge(const core::Node& from_node, const core::Node& to_node, float energy_cost, bool is_highlighted) const;
        void draw_single_node(const core::Node& node, bool is_start, bool is_end) const;
        Color get_edge_color(float energy_cost) const;
        const core::Node* find_node_by_id(const core::Graph& graph, int id) const;
    };
} // namespace ev_router::ui