/**
 * @file day09.cpp
 * @brief Implementation of Day 9: Rectangle Finding
 */

#include "days/day09.hpp"
#include "utils/string_utils.hpp"

#include <algorithm>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

namespace aoc::day09 {

/**
 * @brief Represents a 2D point with integer coordinates
 */
struct Point {
    int x;
    int y;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

/**
 * @brief Hash function for Point to enable use in unordered containers
 */
struct PointHash {
    std::size_t operator()(const Point& p) const {
        return std::hash<long long>()(
            static_cast<long long>(p.x) << 32 | static_cast<unsigned>(p.y)
        );
    }
};

/**
 * @brief Checks if a point is inside the polygon using ray casting algorithm
 *
 * Casts a horizontal ray from the point to the right and counts
 * how many polygon edges it crosses. Odd count = inside.
 *
 * @param x X coordinate of the point
 * @param y Y coordinate of the point
 * @param polygon Vector of points defining the polygon vertices
 * @return true if the point is inside the polygon
 */
[[nodiscard]] bool is_inside_polygon(const int x, const int y,
                                     const std::vector<Point>& polygon) {
    const size_t n = polygon.size();
    int crossings = 0;

    for (size_t i = 0; i < n; ++i) {
        const Point& p1 = polygon[i];
        const Point& p2 = polygon[(i + 1) % n];

        // Check if horizontal ray from (x, y) going right crosses this edge
        if ((p1.y <= y && p2.y > y) || (p2.y <= y && p1.y > y)) {
            // Compute x coordinate of intersection
            const double x_intersect =
                p1.x + static_cast<double>(y - p1.y) / (p2.y - p1.y) * (p2.x - p1.x);
            if (x < x_intersect) {
                crossings++;
            }
        }
    }

    return (crossings % 2) == 1;
}

/**
 * @brief Checks if a point lies on any edge of the polygon
 *
 * @param x X coordinate of the point
 * @param y Y coordinate of the point
 * @param polygon Vector of points defining the polygon vertices
 * @return true if the point is on an edge
 */
[[nodiscard]] bool is_on_edge(const int x, const int y,
                              const std::vector<Point>& polygon) {
    const size_t n = polygon.size();

    for (size_t i = 0; i < n; ++i) {
        const Point& p1 = polygon[i];
        const Point& p2 = polygon[(i + 1) % n];

        if (p1.x == p2.x && x == p1.x) {
            // Vertical edge
            const int min_y = std::min(p1.y, p2.y);
            const int max_y = std::max(p1.y, p2.y);
            if (y >= min_y && y <= max_y) return true;
        } else if (p1.y == p2.y && y == p1.y) {
            // Horizontal edge
            const int min_x = std::min(p1.x, p2.x);
            const int max_x = std::max(p1.x, p2.x);
            if (x >= min_x && x <= max_x) return true;
        }
    }

    return false;
}

/**
 * @brief Checks if a point is valid (on edge or inside polygon)
 *
 * @param x X coordinate of the point
 * @param y Y coordinate of the point
 * @param polygon Vector of points defining the polygon vertices
 * @return true if the point is valid
 */
[[nodiscard]] bool is_valid_tile(const int x, const int y,
                                 const std::vector<Point>& polygon) {
    return is_on_edge(x, y, polygon) || is_inside_polygon(x, y, polygon);
}

/**
 * @brief Compressed grid structure for efficient rectangle queries
 *
 * Uses coordinate compression and prefix sums to enable O(1) rectangle
 * validity queries after O(n^2) preprocessing.
 */
struct CompressedGrid {
    std::vector<int> x_coords;              ///< Sorted unique x coordinates
    std::vector<int> y_coords;              ///< Sorted unique y coordinates
    std::unordered_map<int, int> x_to_idx;  ///< Map x to compressed index
    std::unordered_map<int, int> y_to_idx;  ///< Map y to compressed index
    std::vector<std::vector<int>> prefix_sum;  ///< Prefix sum for counting valid cells
    std::vector<std::vector<bool>> is_valid;   ///< Validity of each compressed cell
};

/**
 * @brief Builds a compressed grid with prefix sums for the given polygon
 *
 * @param polygon Vector of points defining the polygon vertices
 * @return CompressedGrid structure for efficient queries
 */
[[nodiscard]] CompressedGrid build_compressed_grid(const std::vector<Point>& polygon) {
    CompressedGrid grid;

    // Collect all unique x and y coordinates from polygon vertices
    std::set<int> x_set, y_set;
    for (const auto& p : polygon) {
        x_set.insert(p.x);
        y_set.insert(p.y);
    }

    grid.x_coords.assign(x_set.begin(), x_set.end());
    grid.y_coords.assign(y_set.begin(), y_set.end());

    // Build coordinate maps
    for (size_t i = 0; i < grid.x_coords.size(); ++i) {
        grid.x_to_idx[grid.x_coords[i]] = static_cast<int>(i);
    }
    for (size_t i = 0; i < grid.y_coords.size(); ++i) {
        grid.y_to_idx[grid.y_coords[i]] = static_cast<int>(i);
    }

    const size_t nx = grid.x_coords.size();
    const size_t ny = grid.y_coords.size();

    // Build validity grid for each compressed cell
    grid.is_valid.resize(nx, std::vector<bool>(ny, false));
    for (size_t i = 0; i < nx; ++i) {
        for (size_t j = 0; j < ny; ++j) {
            const int x = grid.x_coords[i];
            const int y = grid.y_coords[j];
            grid.is_valid[i][j] = is_valid_tile(x, y, polygon);
        }
    }

    // Build prefix sum for counting valid cells
    grid.prefix_sum.resize(nx + 1, std::vector<int>(ny + 1, 0));
    for (size_t i = 1; i <= nx; ++i) {
        for (size_t j = 1; j <= ny; ++j) {
            grid.prefix_sum[i][j] =
                grid.prefix_sum[i - 1][j] +
                grid.prefix_sum[i][j - 1] -
                grid.prefix_sum[i - 1][j - 1] +
                (grid.is_valid[i - 1][j - 1] ? 1 : 0);
        }
    }

    return grid;
}

/**
 * @brief Counts valid cells in a rectangle using prefix sums
 *
 * @param x1_idx Start x index (inclusive)
 * @param y1_idx Start y index (inclusive)
 * @param x2_idx End x index (inclusive)
 * @param y2_idx End y index (inclusive)
 * @param grid The compressed grid
 * @return Number of valid cells in the rectangle
 */
[[nodiscard]] int count_valid_in_rect(const int x1_idx, const int y1_idx,
                                      const int x2_idx, const int y2_idx,
                                      const CompressedGrid& grid) {
    return grid.prefix_sum[x2_idx + 1][y2_idx + 1] -
           grid.prefix_sum[x1_idx][y2_idx + 1] -
           grid.prefix_sum[x2_idx + 1][y1_idx] +
           grid.prefix_sum[x1_idx][y1_idx];
}

/**
 * @brief Checks if all compressed grid cells in a rectangle are valid
 *
 * @param x1_idx Start x index
 * @param y1_idx Start y index
 * @param x2_idx End x index
 * @param y2_idx End y index
 * @param grid The compressed grid
 * @return true if all cells are valid
 */
[[nodiscard]] bool is_rectangle_valid_compressed(const int x1_idx, const int y1_idx,
                                                 const int x2_idx, const int y2_idx,
                                                 const CompressedGrid& grid) {
    const int total_cells = (x2_idx - x1_idx + 1) * (y2_idx - y1_idx + 1);
    const int valid_cells = count_valid_in_rect(x1_idx, y1_idx, x2_idx, y2_idx, grid);
    return valid_cells == total_cells;
}

/**
 * @brief Checks if a rectangle contains only valid tiles
 *
 * Performs a thorough check including grid points and centers of sub-rectangles.
 *
 * @param x1 Start x coordinate
 * @param y1 Start y coordinate
 * @param x2 End x coordinate
 * @param y2 End y coordinate
 * @param polygon The polygon defining valid area
 * @param grid The compressed grid
 * @return true if all tiles in the rectangle are valid
 */
[[nodiscard]] bool is_full_rectangle_valid(const int x1, const int y1,
                                           const int x2, const int y2,
                                           const std::vector<Point>& polygon,
                                           const CompressedGrid& grid) {
    // Quick check: are all grid points in the rectangle valid?
    const int x1_idx = grid.x_to_idx.at(x1);
    const int y1_idx = grid.y_to_idx.at(y1);
    const int x2_idx = grid.x_to_idx.at(x2);
    const int y2_idx = grid.y_to_idx.at(y2);

    if (!is_rectangle_valid_compressed(x1_idx, y1_idx, x2_idx, y2_idx, grid)) {
        return false;
    }

    // Check centers of sub-rectangles between grid lines
    for (int i = x1_idx; i < x2_idx; ++i) {
        for (int j = y1_idx; j < y2_idx; ++j) {
            const int cx = (grid.x_coords[i] + grid.x_coords[i + 1]) / 2;
            const int cy = (grid.y_coords[j] + grid.y_coords[j + 1]) / 2;

            if (!is_valid_tile(cx, cy, polygon)) {
                return false;
            }
        }
    }

    // Check centers of edge segments along top and bottom
    for (int i = x1_idx; i < x2_idx; ++i) {
        const int cx = (grid.x_coords[i] + grid.x_coords[i + 1]) / 2;
        if (!is_valid_tile(cx, y1, polygon) || !is_valid_tile(cx, y2, polygon)) {
            return false;
        }
    }

    // Check centers of edge segments along left and right
    for (int j = y1_idx; j < y2_idx; ++j) {
        const int cy = (grid.y_coords[j] + grid.y_coords[j + 1]) / 2;
        if (!is_valid_tile(x1, cy, polygon) || !is_valid_tile(x2, cy, polygon)) {
            return false;
        }
    }

    return true;
}

std::string solve_part1(const std::vector<std::string>& input) {
    // Parse points from input
    std::vector<Point> points;
    for (const auto& line : input) {
        auto parts = utils::split(line, ',');
        points.emplace_back(std::stoi(parts[0]), std::stoi(parts[1]));
    }

    // Find the largest rectangle area from any two points
    long max_area = 0;
    for (size_t i = 0; i < points.size(); ++i) {
        for (size_t j = i + 1; j < points.size(); ++j) {
            const long dx = std::abs(points[i].x - points[j].x) + 1;
            const long dy = std::abs(points[i].y - points[j].y) + 1;
            const long area = dx * dy;
            max_area = std::max(max_area, area);
        }
    }

    return std::to_string(max_area);
}

std::string solve_part2(const std::vector<std::string>& input) {
    // Parse points from input
    std::vector<Point> points;
    for (const auto& line : input) {
        auto parts = utils::split(line, ',');
        points.emplace_back(std::stoi(parts[0]), std::stoi(parts[1]));
    }

    // Build compressed grid with prefix sums
    const auto grid = build_compressed_grid(points);

    // Find the largest valid rectangle with corners at polygon vertices
    long max_area = 0;
    for (size_t i = 0; i < points.size(); ++i) {
        for (size_t j = i + 1; j < points.size(); ++j) {
            const int x1 = std::min(points[i].x, points[j].x);
            const int y1 = std::min(points[i].y, points[j].y);
            const int x2 = std::max(points[i].x, points[j].x);
            const int y2 = std::max(points[i].y, points[j].y);

            // Check if rectangle is valid
            if (!is_full_rectangle_valid(x1, y1, x2, y2, points, grid)) {
                continue;
            }

            const long dx = static_cast<long>(x2 - x1) + 1;
            const long dy = static_cast<long>(y2 - y1) + 1;
            const long area = dx * dy;
            max_area = std::max(max_area, area);
        }
    }

    return std::to_string(max_area);
}

} // namespace aoc::day09
