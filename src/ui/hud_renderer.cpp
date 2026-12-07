#include "ui/hud_renderer.hpp"
#include <algorithm>
#include <string>

namespace ev_router::ui {

    void HudRenderer::render_sidebar(
        const core::Graph& graph,
        int start_node,
        int end_node,
        float initial_battery,
        float max_battery,
        const core::RouteResult& result
    ) const {
        const int screen_w = GetScreenWidth();
        const int screen_h = GetScreenHeight();
        const int box_x = screen_w - PANEL_WIDTH - PANEL_MARGIN;
        const int box_y = PANEL_MARGIN;
        const int box_h = screen_h - (PANEL_MARGIN * 2);

        DrawRectangle(box_x, box_y, PANEL_WIDTH, box_h, Fade(RAYWHITE, 0.95f));
        DrawRectangleLines(box_x, box_y, PANEL_WIDTH, box_h, { 173, 181, 189, 255 });

        int cursor_y = box_y + PADDING;
        const int content_x = box_x + PADDING;
        const int inner_w = PANEL_WIDTH - (PADDING * 2);

        DrawText("TELEMETRIA DA ROTA (EV)", content_x, cursor_y, 18, { 24, 100, 171, 255 });
        cursor_y += 28;
        DrawLine(content_x, cursor_y, content_x + inner_w, cursor_y, { 206, 212, 218, 255 });
        cursor_y += 12;

        const std::string origin_name = (start_node >= 0 && start_node < static_cast<int>(graph.nodes.size()))
            ? std::to_string(start_node) + " - " + graph.nodes[start_node].name
            : "Nenhum";
        const std::string dest_name = (end_node >= 0 && end_node < static_cast<int>(graph.nodes.size()))
            ? std::to_string(end_node) + " - " + graph.nodes[end_node].name
            : "Nenhum";

        DrawText("Origem:", content_x, cursor_y, 14, GRAY);
        cursor_y += 17;
        DrawText(origin_name.c_str(), content_x, cursor_y, 15, DARKGRAY);
        cursor_y += 24;

        DrawText("Destino:", content_x, cursor_y, 14, GRAY);
        cursor_y += 17;
        DrawText(dest_name.c_str(), content_x, cursor_y, 15, DARKGRAY);
        cursor_y += 26;

        DrawLine(content_x, cursor_y, content_x + inner_w, cursor_y, { 206, 212, 218, 255 });
        cursor_y += 12;

        DrawText(
            TextFormat("Bateria Inicial: %.1f / %.1f kWh", initial_battery, max_battery),
            content_x,
            cursor_y,
            15,
            DARKGRAY
        );
        cursor_y += 22;

        if (result.reachable && !result.has_negative_cycle) {
            const Color cost_color = (result.total_energy_cost < 0.0f) ? DARKGREEN : DARKGRAY;
            DrawText(
                TextFormat("Custo Liquido: %+.1f kWh", result.total_energy_cost),
                content_x,
                cursor_y,
                15,
                cost_color
            );
            cursor_y += 22;

            const Color bat_color = result.battery_depleted ? RED : DARKGREEN;
            DrawText(
                TextFormat("Bateria Final Est.: %.1f kWh", result.final_battery),
                content_x,
                cursor_y,
                15,
                bat_color
            );
            cursor_y += 22;

            const float ratio = std::clamp(result.final_battery / max_battery, 0.0f, 1.0f);
            DrawRectangle(content_x, cursor_y, inner_w, 14, { 222, 226, 230, 255 });
            DrawRectangle(content_x, cursor_y, static_cast<int>(inner_w * ratio), 14, bat_color);
            DrawRectangleLines(content_x, cursor_y, inner_w, 14, GRAY);
            cursor_y += 26;
        } else {
            DrawText("Custo Liquido: -- kWh", content_x, cursor_y, 15, GRAY);
            cursor_y += 22;
            DrawText("Bateria Final Est.: -- kWh", content_x, cursor_y, 15, GRAY);
            cursor_y += 26;
        }

        DrawLine(content_x, cursor_y, content_x + inner_w, cursor_y, { 206, 212, 218, 255 });
        cursor_y += 12;

        DrawText("Historico por Parada:", content_x, cursor_y, 16, { 24, 100, 171, 255 });
        cursor_y += 24;

        if (result.reachable && !result.has_negative_cycle && result.path.size() == result.battery_history.size()) {
            for (size_t i = 0; i < result.path.size(); ++i) {
                const int node_id = result.path[i];
                const float bat = result.battery_history[i];
                const Color step_color = (bat <= 0.0f) ? RED : DARKGRAY;

                std::string step_label = std::to_string(i + 1) + ". [" + std::to_string(node_id) + "] " + graph.nodes[node_id].name;
                DrawText(step_label.c_str(), content_x, cursor_y, 14, step_color);
                cursor_y += 17;

                DrawText(TextFormat("   Carga: %.1f kWh", bat), content_x, cursor_y, 14, step_color);
                cursor_y += 22;

                if (cursor_y > box_y + box_h - 65) {
                    break;
                }
            }
        } else {
            DrawText("Nenhuma rota valida calculada.", content_x, cursor_y, 14, GRAY);
        }

        const int footer_y = box_y + box_h - 46;
        DrawLine(content_x, footer_y - 6, content_x + inner_w, footer_y - 6, { 206, 212, 218, 255 });
        DrawText("[1/2] Mapas | [Clique Esq/Dir] Nos", content_x, footer_y, 13, GRAY);
        DrawText("[Setas Cima/Baixo] Bateria Inicial", content_x, footer_y + 18, 13, GRAY);
    }

    void HudRenderer::render_alerts(const core::RouteResult& result, int screen_width) const {
        int banner_y = 16;

        if (result.has_negative_cycle) {
            draw_banner(
                "ALERTA: CICLO NEGATIVO DETECTADO NO GRAFO",
                { 201, 42, 42, 245 },
                { 134, 21, 21, 255 },
                banner_y,
                screen_width
            );
            return;
        }

        if (!result.reachable) {
            draw_banner(
                "DESTINO INALCANCAVEL A PARTIR DA ORIGEM",
                { 217, 119, 6, 245 },
                { 146, 64, 14, 255 },
                banner_y,
                screen_width
            );
            return;
        }

        if (result.battery_depleted) {
            draw_banner(
                "AVISO: BATERIA INSUFICIENTE PARA COMPLETAR O TRAJETO",
                { 220, 38, 38, 245 },
                { 153, 27, 27, 255 },
                banner_y,
                screen_width
            );
        }
    }

    void HudRenderer::draw_banner(const char* text, Color bg_color, Color border_color, int y, int screen_width) const {
        constexpr int font_size = 16;
        const int text_w = MeasureText(text, font_size);
        const int box_w = text_w + 36;
        constexpr int box_h = 38;
        const int available_w = screen_width - PANEL_WIDTH - (PANEL_MARGIN * 2);
        const int box_x = std::max(PANEL_MARGIN, (available_w - box_w) / 2);

        DrawRectangle(box_x, y, box_w, box_h, bg_color);
        DrawRectangleLines(box_x, y, box_w, box_h, border_color);
        DrawText(text, box_x + 18, y + (box_h - font_size) / 2, font_size, RAYWHITE);
    }

}