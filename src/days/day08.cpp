/**
 * @file day08.cpp
 * @brief Implementation of Day 8: 3D Point Clustering
 */

#include "days/day08.hpp"
#include "utils/string_utils.hpp"

#include <algorithm>
#include <queue>
#include <string>
#include <vector>

namespace aoc::day08 {

/**
 * @brief Union-Find (Disjoint Set Union) data structure
 *
 * Implements path compression and union by rank for efficient
 * cluster management operations.
 */
class UnionFind {
public:
    /**
     * @brief Constructs a Union-Find structure with n elements
     * @param n Number of elements (each starts in its own set)
     */
    explicit UnionFind(const size_t n)
        : parent_(n)
        , rank_(n, 0)
        , size_(n, 1)
        , num_elements_(n) {
        // Initialize each element as its own parent
        for (size_t i = 0; i < n; ++i) {
            parent_[i] = static_cast<int>(i);
        }
    }

    /**
     * @brief Finds the root of the set containing element x
     *
     * Uses path compression for efficiency.
     *
     * @param x Element to find the root for
     * @return Root element of the set
     */
    [[nodiscard]] int find(const int x) {
        if (parent_[x] != x) {
            parent_[x] = find(parent_[x]);  // Path compression
        }
        return parent_[x];
    }

    /**
     * @brief Unites the sets containing elements x and y
     *
     * Uses union by rank to keep trees balanced.
     *
     * @param x First element
     * @param y Second element
     */
    void unite(const int x, const int y) {
        const int root_x = find(x);
        const int root_y = find(y);

        if (root_x == root_y) {
            return;  // Already in the same set
        }

        // Union by rank: attach smaller tree under larger tree
        if (rank_[root_x] < rank_[root_y]) {
            parent_[root_x] = root_y;
            size_[root_y] += size_[root_x];
            check_united(root_y);
        } else if (rank_[root_x] > rank_[root_y]) {
            parent_[root_y] = root_x;
            size_[root_x] += size_[root_y];
            check_united(root_x);
        } else {
            parent_[root_y] = root_x;
            size_[root_x] += size_[root_y];
            ++rank_[root_x];
            check_united(root_x);
        }
    }

    /**
     * @brief Gets the sizes of all distinct clusters
     * @return Vector of cluster sizes
     */
    [[nodiscard]] std::vector<size_t> get_cluster_sizes() const {
        std::vector<size_t> sizes;
        for (size_t i = 0; i < parent_.size(); ++i) {
            if (parent_[i] == static_cast<int>(i)) {
                sizes.push_back(size_[i]);
            }
        }
        return sizes;
    }

    /**
     * @brief Checks if all elements are in a single cluster
     * @return true if all elements are united, false otherwise
     */
    [[nodiscard]] bool is_united() const {
        return united_;
    }

private:
    std::vector<int> parent_;
    std::vector<int> rank_;
    std::vector<size_t> size_;
    size_t num_elements_;
    bool united_ = false;

    void check_united(const int root) {
        if (size_[root] == num_elements_) {
            united_ = true;
        }
    }
};

/**
 * @brief Represents a point in 3D space
 */
struct Point3D {
    int x;
    int y;
    int z;

    /**
     * @brief Constructs a Point3D from a comma-separated string
     * @param input String in format "x,y,z"
     */
    explicit Point3D(const std::string& input) {
        const std::vector<std::string> parts = utils::split(input, ',');
        x = std::stoi(parts[0]);
        y = std::stoi(parts[1]);
        z = std::stoi(parts[2]);
    }

    /**
     * @brief Calculates the squared Euclidean distance to another point
     *
     * Uses squared distance to avoid floating-point operations.
     *
     * @param other The other point
     * @return Squared distance between the two points
     */
    [[nodiscard]] int64_t distance_squared_to(const Point3D& other) const {
        const auto dx = static_cast<int64_t>(x) - static_cast<int64_t>(other.x);
        const auto dy = static_cast<int64_t>(y) - static_cast<int64_t>(other.y);
        const auto dz = static_cast<int64_t>(z) - static_cast<int64_t>(other.z);
        return dx * dx + dy * dy + dz * dz;
    }
};

/**
 * @brief Represents an edge between two points with its distance
 */
struct Edge {
    int64_t distance_squared;
    int point_a;
    int point_b;

    /// Comparison operator for min-heap ordering (smaller distances first)
    bool operator>(const Edge& other) const {
        return distance_squared > other.distance_squared;
    }
};

std::string solve_part1(const std::vector<std::string>& input) {
    const auto num_points = static_cast<int>(input.size());

    // Parse all points
    std::vector<Point3D> points;
    points.reserve(num_points);
    for (const auto& line : input) {
        points.emplace_back(line);
    }

    // Pre-compute all pairwise distances and store in a min-heap
    std::priority_queue<Edge, std::vector<Edge>, std::greater<>> edge_queue;
    for (int i = 0; i < num_points; ++i) {
        for (int j = i + 1; j < num_points; ++j) {
            edge_queue.push({points[i].distance_squared_to(points[j]), i, j});
        }
    }

    // Track connected edges using a flat array for O(1) lookup
    // Index = i * num_points + j where i < j
    std::vector<bool> connected(static_cast<size_t>(num_points) * num_points, false);

    auto is_connected = [&connected, num_points](const int i, const int j) -> bool {
        const int a = std::min(i, j);
        const int b = std::max(i, j);
        return connected[static_cast<size_t>(a) * num_points + b];
    };

    auto mark_connected = [&connected, num_points](const int i, const int j) {
        const int a = std::min(i, j);
        const int b = std::max(i, j);
        connected[static_cast<size_t>(a) * num_points + b] = true;
    };

    // Union-Find for efficient cluster management
    UnionFind uf(num_points);

    // Connect 1000 closest pairs that haven't been connected yet
    int connections_made = 0;
    while (connections_made < 1000 && !edge_queue.empty()) {
        const Edge edge = edge_queue.top();
        edge_queue.pop();

        if (!is_connected(edge.point_a, edge.point_b)) {
            mark_connected(edge.point_a, edge.point_b);
            uf.unite(edge.point_a, edge.point_b);
            ++connections_made;
        }
    }

    // Get cluster sizes and find the three largest
    std::vector<size_t> cluster_sizes = uf.get_cluster_sizes();
    std::ranges::partial_sort(
        cluster_sizes,
        cluster_sizes.begin() + std::min(3, static_cast<int>(cluster_sizes.size())),
        std::greater<>()
    );

    // Multiply the three largest cluster sizes
    size_t result = 1;
    const int count = std::min(3, static_cast<int>(cluster_sizes.size()));
    for (int i = 0; i < count; ++i) {
        result *= cluster_sizes[i];
    }

    return std::to_string(result);
}

std::string solve_part2(const std::vector<std::string>& input) {
    const auto num_points = static_cast<int>(input.size());

    // Parse all points
    std::vector<Point3D> points;
    points.reserve(num_points);
    for (const auto& line : input) {
        points.emplace_back(line);
    }

    // Pre-compute all pairwise distances and store in a min-heap
    std::priority_queue<Edge, std::vector<Edge>, std::greater<>> edge_queue;
    for (int i = 0; i < num_points; ++i) {
        for (int j = i + 1; j < num_points; ++j) {
            edge_queue.push({points[i].distance_squared_to(points[j]), i, j});
        }
    }

    // Track connected edges
    std::vector<bool> connected(static_cast<size_t>(num_points) * num_points, false);

    auto is_connected = [&connected, num_points](const int i, const int j) -> bool {
        const int a = std::min(i, j);
        const int b = std::max(i, j);
        return connected[static_cast<size_t>(a) * num_points + b];
    };

    auto mark_connected = [&connected, num_points](const int i, const int j) {
        const int a = std::min(i, j);
        const int b = std::max(i, j);
        connected[static_cast<size_t>(a) * num_points + b] = true;
    };

    // Union-Find for efficient cluster management
    UnionFind uf(num_points);

    // Connect edges until all points are in one cluster
    Edge last_edge{};
    while (!uf.is_united() && !edge_queue.empty()) {
        last_edge = edge_queue.top();
        edge_queue.pop();

        if (!is_connected(last_edge.point_a, last_edge.point_b)) {
            mark_connected(last_edge.point_a, last_edge.point_b);
            uf.unite(last_edge.point_a, last_edge.point_b);
        }
    }

    // Return the product of x-coordinates of the unifying edge endpoints
    const long result = static_cast<long>(points[last_edge.point_a].x) *
                        static_cast<long>(points[last_edge.point_b].x);

    return std::to_string(result);
}

} // namespace aoc::day08
