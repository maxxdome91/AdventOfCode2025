/**
 * @file day11.cpp
 * @brief Implementation of Day 11: Graph Path Counting
 */

#include "days/day11.hpp"

#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace aoc::day11 {

/// Type alias for the adjacency list representation of the graph
using Graph = std::unordered_map<std::string, std::vector<std::string>>;

/// Type alias for the memoization cache
using Cache = std::unordered_map<std::string, size_t>;

/**
 * @brief Parses the input into a graph adjacency list
 *
 * Input format: "node: neighbor1 neighbor2 neighbor3"
 *
 * @param input Vector of strings defining graph edges
 * @return Graph represented as an adjacency list
 */
Graph parse_input(const std::vector<std::string>& input) {
    Graph graph;

    for (const auto& line : input) {
        const size_t colon_pos = line.find(':');
        if (colon_pos == std::string::npos) {
            continue;
        }

        const std::string key = line.substr(0, colon_pos);
        const std::string values_str = line.substr(colon_pos + 1);

        std::istringstream iss(values_str);
        std::vector<std::string> neighbors;
        std::string neighbor;

        while (iss >> neighbor) {
            neighbors.push_back(neighbor);
        }

        graph[key] = neighbors;
    }

    return graph;
}

/**
 * @brief Counts paths from start to end using DFS with memoization
 *
 * Uses depth-first search to explore all paths, caching results
 * to avoid redundant computation.
 *
 * @param graph The graph to traverse
 * @param current Current node in the traversal
 * @param end Target node to reach
 * @param cache Memoization cache for path counts
 * @return Number of distinct paths from current to end
 */
size_t count_paths(const Graph& graph, const std::string& current,
                   const std::string& end, Cache& cache) {
    // Base case: reached the destination
    if (current == end) {
        return 1;
    }

    // Check if current node has outgoing edges
    if (!graph.contains(current)) {
        return 0;
    }

    // Check cache for previously computed result
    if (cache.contains(current)) {
        return cache[current];
    }

    // Recursively count paths through all neighbors
    size_t total_paths = 0;
    for (const auto& neighbor : graph.at(current)) {
        total_paths += count_paths(graph, neighbor, end, cache);
    }

    // Cache and return the result
    cache[current] = total_paths;
    return total_paths;
}

std::string solve_part1(const std::vector<std::string>& input) {
    const Graph graph = parse_input(input);
    Cache cache;

    const size_t path_count = count_paths(graph, "you", "out", cache);

    return std::to_string(path_count);
}

std::string solve_part2(const std::vector<std::string>& input) {
    const Graph graph = parse_input(input);

    // Calculate path counts through different intermediate node combinations
    // Route A: svr -> dac -> fft -> out
    // Route B: svr -> fft -> dac -> out

    Cache cache;

    // Route A segments
    const size_t paths_svr_dac = count_paths(graph, "svr", "dac", cache);
    cache.clear();

    const size_t paths_dac_fft = count_paths(graph, "dac", "fft", cache);
    cache.clear();

    const size_t paths_fft_out = count_paths(graph, "fft", "out", cache);
    cache.clear();

    // Route B segments
    const size_t paths_svr_fft = count_paths(graph, "svr", "fft", cache);
    cache.clear();

    const size_t paths_fft_dac = count_paths(graph, "fft", "dac", cache);
    cache.clear();

    const size_t paths_dac_out = count_paths(graph, "dac", "out", cache);

    // Calculate total paths for each route
    const size_t route_a_total = paths_svr_dac * paths_dac_fft * paths_fft_out;
    const size_t route_b_total = paths_svr_fft * paths_fft_dac * paths_dac_out;

    // Return the maximum of the two routes
    const size_t max_paths = std::max(route_a_total, route_b_total);

    return std::to_string(max_paths);
}

} // namespace aoc::day11
