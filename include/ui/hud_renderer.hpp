#pragma once

#include <raylib.h>
#include "core/graph.hpp"
#include "core/bellman_ford.hpp"

namespace ev_router::ui {

    class HudRenderer {
    public:
        HudRenderer() = default;
        ~HudRenderer() = default;

        void render_sidebar(
            const core::Graph& graph,
            int start_node,
            int end_node,
            float initial_battery,
            float max_battery,
            const core::RouteResult& result
        ) const;

        void render_alerts(const core::RouteResult& result, int screen_width) const;

    private:
        static constexpr int PANEL_WIDTH = 320;
        static constexpr int PANEL_MARGIN = 16;
        static constexpr int PADDING = 14;

        void draw_banner(const char* text, Color bg_color, Color border_color, int y, int screen_width) const;
    };

}