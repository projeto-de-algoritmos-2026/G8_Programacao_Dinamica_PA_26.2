#pragma once
#include <vector>
#include "core/graph.hpp"

namespace ev_router::core {

    struct RouteResult {
        bool reachable = false;
        bool has_negative_cycle = false;
        bool battery_depleted = false;
        float total_energy_cost = 0.0f;
        float final_battery = 0.0f;
        std::vector<float> distances;
        std::vector<int> parents;
        std::vector<int> path;
        std::vector<float> battery_history;
    };

    RouteResult find_optimal_ev_route(
        const Graph& graph,
        int start_node,
        int end_node,
        float initial_battery,
        float max_battery
    );

}