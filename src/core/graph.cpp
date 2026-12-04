#include "core/graph.hpp"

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

        add_node(0, "Vale Central", 150.0f, 380.0f);
        add_node(1, "Miradouro Norte", 430.0f, 180.0f);
        add_node(2, "Planicie Sul", 430.0f, 580.0f);
        add_node(3, "Pico da Serra", 740.0f, 180.0f);
        add_node(4, "Vale Verde", 740.0f, 580.0f);
        add_node(5, "Cidade Costeira", 1080.0f, 380.0f);

        add_edge(0, 1, 11.0f);
        add_edge(1, 0, -4.5f);

        add_edge(1, 3, 2.5f);
        add_edge(3, 1, 2.5f);

        add_edge(3, 4, -5.5f);
        add_edge(4, 3, 13.0f);

        add_edge(4, 5, -3.0f);
        add_edge(5, 4, 10.5f);

        add_edge(0, 2, 4.0f);
        add_edge(2, 0, 4.0f);

        add_edge(2, 5, 4.0f);
        add_edge(5, 2, 4.0f);

        add_edge(1, 2, 3.0f);
        add_edge(2, 1, 3.0f);

        add_edge(2, 4, 3.5f);
        add_edge(4, 2, 3.5f);
    }

    void Graph::load_negative_cycle_preset() {
        nodes.clear();
        edges.clear();

        add_node(0, "Terminal Oeste", 180.0f, 380.0f);
        add_node(1, "Estacao Alfa", 460.0f, 200.0f);
        add_node(2, "Estacao Beta", 780.0f, 200.0f);
        add_node(3, "Estacao Gama", 620.0f, 540.0f);
        add_node(4, "Terminal Leste", 1060.0f, 380.0f);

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