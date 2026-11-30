#include "core/graph.hpp"

namespace ev_router::core {

    void Graph::add_node(int id, const std::string& name, float x, float y) {
        nodes.push_back({ id, name, x, y });
    }

    void Graph::add_edge(int from, int to, float energy_cost) {
        TerrainType terrain = TerrainType::FLAT;
        if (energy_cost > 0.0f) {
            terrain = TerrainType::UPHILL;
        } else if (energy_cost < 0.0f) {
            terrain = TerrainType::DOWNHILL;
        }
        edges.push_back({ from, to, energy_cost, terrain });
    }

    void Graph::load_mountain_preset() {
        nodes.clear();
        edges.clear();

        add_node(0, "Base Urbana", 220.0f, 520.0f);
        add_node(1, "Vale Oeste", 480.0f, 580.0f);
        add_node(2, "Posto Serra", 540.0f, 340.0f);
        add_node(3, "Mirante Alto", 820.0f, 180.0f);
        add_node(4, "Usina Hidrica", 860.0f, 480.0f);
        add_node(5, "Cidade Destino", 1120.0f, 340.0f);

        add_edge(0, 1, 5.0f);
        add_edge(0, 2, 14.0f);
        add_edge(1, 2, 8.0f);
        add_edge(2, 3, 18.0f);
        add_edge(3, 4, -10.0f); // Descida íngreme com regeneração de bateria
        add_edge(3, 5, -4.0f);  // Descida suave
        add_edge(4, 5, 6.0f);
    }

    void Graph::load_negative_cycle_preset() {
        nodes.clear();
        edges.clear();

        add_node(0, "Estacao Alfa", 280.0f, 380.0f);
        add_node(1, "Pico Norte", 620.0f, 200.0f);
        add_node(2, "Canyon Sul", 620.0f, 560.0f);
        add_node(3, "Terminal Leste", 1020.0f, 380.0f);

        // Ciclo negativo entre 1 -> 2 -> 1 (ganho infinito irrealista para teste do Bellman-Ford)
        add_edge(0, 1, 10.0f);
        add_edge(1, 2, -12.0f);
        add_edge(2, 1, 5.0f);
        add_edge(2, 3, 8.0f);
    }

} // namespace ev_router::core