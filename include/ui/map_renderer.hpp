#pragma once

#include "raylib.h"
#include "core/graph.hpp" 

namespace ev_router::ui {

    class MapRenderer {
    public:
        MapRenderer() = default;
        ~MapRenderer() = default;

        void render_nodes(const core::Graph& graph) const;

        void render_legend() const;

    private:
        static constexpr float NODE_RADIUS = 15.0f;
        static constexpr float BORDER_THICKNESS = 2.5f;
        static constexpr int ID_FONT_SIZE = 15;
        static constexpr int NAME_FONT_SIZE = 16;

        const Color node_fill_color_ = { 34, 139, 230, 255 };   // Azul vibrante
        const Color node_border_color_ = { 24, 100, 171, 255 }; // Azul escuro
        const Color id_text_color_ = RAYWHITE;
        const Color name_text_color_ = { 33, 37, 41, 255 };     // Cinza chumbo

        void draw_single_node(const core::Node& node) const;
    };
} // namespace ev_router::ui