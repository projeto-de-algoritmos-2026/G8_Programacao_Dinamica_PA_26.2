#include "core/bellman_ford.hpp"
#include <algorithm>
#include <limits>

namespace ev_router::core {

    RouteResult find_optimal_ev_route(
        const Graph& graph,
        int start_node,
        int end_node,
        float initial_battery,
        float max_battery
    ) {
        RouteResult result;
        const int n = static_cast<int>(graph.nodes.size());

        if (n == 0 || start_node < 0 || start_node >= n || end_node < 0 || end_node >= n) {
            return result;
        }

        constexpr float INF = std::numeric_limits<float>::infinity();
        result.distances.assign(n, INF);
        result.parents.assign(n, -1);
        result.distances[start_node] = 0.0f;

        for (int i = 0; i < n - 1; ++i) {
            bool updated = false;
            for (const auto& edge : graph.edges) {
                if (result.distances[edge.from] != INF &&
                    result.distances[edge.from] + edge.energy_cost < result.distances[edge.to]) {
                    result.distances[edge.to] = result.distances[edge.from] + edge.energy_cost;
                    result.parents[edge.to] = edge.from;
                    updated = true;
                }
            }
            if (!updated) {
                break;
            }
        }

        for (const auto& edge : graph.edges) {
            if (result.distances[edge.from] != INF &&
                result.distances[edge.from] + edge.energy_cost < result.distances[edge.to]) {
                result.has_negative_cycle = true;
                return result;
            }
        }

        if (result.distances[end_node] == INF) {
            return result;
        }

        result.reachable = true;
        result.total_energy_cost = result.distances[end_node];

        for (int curr = end_node; curr != -1; curr = result.parents[curr]) {
            result.path.push_back(curr);
        }
        std::reverse(result.path.begin(), result.path.end());

        float current_battery = std::min(initial_battery, max_battery);
        result.battery_history.push_back(current_battery);

        if (current_battery <= 0.0f) {
            result.battery_depleted = true;
        }

        for (size_t i = 0; i + 1 < result.path.size(); ++i) {
            const int u = result.path[i];
            const int v = result.path[i + 1];
            const float step_cost = result.distances[v] - result.distances[u];

            current_battery -= step_cost;
            if (current_battery > max_battery) {
                current_battery = max_battery;
            }
            if (current_battery <= 0.0f) {
                result.battery_depleted = true;
            }
            result.battery_history.push_back(current_battery);
        }

        result.final_battery = current_battery;
        return result;
    }

}