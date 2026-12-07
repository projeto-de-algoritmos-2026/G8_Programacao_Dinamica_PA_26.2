#pragma once
#include <string>
#include <vector>

namespace ev_router::core {

    enum class TerrainType {
        FLAT,
        UPHILL,
        DOWNHILL
    };

    struct Node {
        int id;
        std::string name;
        float x;
        float y;
    };

    struct Edge {
        int from;
        int to;
        float energy_cost;
        TerrainType terrain;
    };

    struct Graph {
        std::vector<Node> nodes;
        std::vector<Edge> edges;

        void add_node(int id, const std::string& name, float x, float y);
        void add_edge(int from, int to, float energy_cost);
        void load_mountain_preset();
        void load_valid_mountain_preset();
        void load_negative_cycle_preset();
    };

}