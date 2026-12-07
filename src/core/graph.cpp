#include "core/graph.hpp"
#include <cmath>
#include <random>
#include <utility>

namespace ev_router::core {

    void Graph::add_node(int id, const std::string& name, float x, float y) {
        nodes.push_back({ id, name, x, y });
    }

    void Graph::add_edge(int from, int to, float energy_cost) {
        TerrainType terrain = TerrainType::FLAT;
        if (energy_cost < 0.0f) {
            terrain = TerrainType::DOWNHILL;
        } else if (energy_cost > 5.0f) {
            terrain = TerrainType::UPHILL;
        }
        edges.push_back({ from, to, energy_cost, terrain });
    }

    void Graph::load_mountain_preset() {
        nodes.clear();
        edges.clear();

        add_node(0, "Vale Central", 110.0f, 320.0f);
        add_node(1, "Miradouro Norte", 340.0f, 140.0f);
        add_node(2, "Planicie Sul", 340.0f, 510.0f);
        add_node(3, "Pico da Serra", 600.0f, 140.0f);
        add_node(4, "Vale Verde", 600.0f, 510.0f);
        add_node(5, "Cidade Costeira", 840.0f, 320.0f);

        static std::random_device rd;
        static std::mt19937 gen(rd());

        auto random_cost = [&](int min_half_kwh, int max_half_kwh) -> float {
            std::uniform_int_distribution<int> dist(min_half_kwh, max_half_kwh);
            int half_steps = dist(gen);
            if (half_steps == 0) {
                half_steps = 1;
            }
            return static_cast<float>(half_steps) * 0.5f;
        };

        add_edge(0, 1, random_cost(16, 28));
        add_edge(1, 0, random_cost(-11, 4));

        add_edge(1, 3, random_cost(-7, 10));
        add_edge(3, 1, random_cost(-7, 10));

        add_edge(3, 4, random_cost(-13, -4));
        add_edge(4, 3, random_cost(16, 28));

        add_edge(4, 5, random_cost(-11, 5));
        add_edge(5, 4, random_cost(14, 26));

        add_edge(0, 2, random_cost(4, 10));
        add_edge(2, 0, random_cost(4, 10));

        add_edge(2, 5, random_cost(4, 10));
        add_edge(5, 2, random_cost(4, 10));

        add_edge(1, 2, random_cost(-9, 9));
        add_edge(2, 1, random_cost(-9, 9));

        add_edge(2, 4, random_cost(-9, 9));
        add_edge(4, 2, random_cost(-9, 9));
    }

    void Graph::load_valid_mountain_preset() {
        nodes.clear();
        edges.clear();

        add_node(0, "Vale Central", 110.0f, 320.0f);
        add_node(1, "Miradouro Norte", 340.0f, 140.0f);
        add_node(2, "Planicie Sul", 340.0f, 510.0f);
        add_node(3, "Pico da Serra", 600.0f, 140.0f);
        add_node(4, "Vale Verde", 600.0f, 510.0f);
        add_node(5, "Cidade Costeira", 840.0f, 320.0f);

        static std::random_device rd;
        static std::mt19937 gen(rd());

        auto random_half_steps = [&](int min_steps, int max_steps) -> int {
            std::uniform_int_distribution<int> dist(min_steps, max_steps);
            return dist(gen);
        };

        const int potential[6] = {
            random_half_steps(2, 5),
            random_half_steps(16, 24),
            random_half_steps(3, 7),
            random_half_steps(18, 26),
            random_half_steps(2, 6),
            random_half_steps(0, 3)
        };

        const std::pair<int, int> pairs[] = {
            { 0, 1 }, { 1, 3 }, { 3, 4 }, { 4, 5 },
            { 0, 2 }, { 2, 5 }, { 1, 2 }, { 2, 4 }
        };

        for (const auto& [u, v] : pairs) {
            const int drag_uv = random_half_steps(4, 8);
            const int drag_vu = random_half_steps(4, 8);

            int steps_uv = drag_uv + (potential[v] - potential[u]);
            int steps_vu = drag_vu + (potential[u] - potential[v]);

            if (steps_uv == 0) {
                steps_uv = 1;
            }
            if (steps_vu == 0) {
                steps_vu = 1;
            }

            add_edge(u, v, static_cast<float>(steps_uv) * 0.5f);
            add_edge(v, u, static_cast<float>(steps_vu) * 0.5f);
        }
    }

    void Graph::load_negative_cycle_preset() {
        nodes.clear();
        edges.clear();

        add_node(0, "Terminal Oeste", 120.0f, 320.0f);
        add_node(1, "Estacao Alfa", 360.0f, 160.0f);
        add_node(2, "Estacao Beta", 620.0f, 160.0f);
        add_node(3, "Estacao Gama", 490.0f, 490.0f);
        add_node(4, "Terminal Leste", 840.0f, 320.0f);

        add_edge(0, 1, 3.0f);
        add_edge(1, 0, 3.0f);

        add_edge(1, 2, -4.0f);
        add_edge(2, 3, -3.5f);
        add_edge(3, 1, 2.5f);

        add_edge(2, 4, 3.0f);
        add_edge(4, 2, 3.0f);

        add_edge(3, 4, 4.0f);
        add_edge(4, 3, 4.0f);
    }

}