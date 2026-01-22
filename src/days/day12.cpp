/**
 * @file day12.cpp
 * @brief Implementation of Day 12: Shape Packing Puzzle
 */

#include "days/day12.hpp"

#include <algorithm>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace aoc::day12 {

/// Type alias for a shape represented as a vector of (row, col) offsets
using Shape = std::vector<std::pair<int, int>>;

/**
 * @brief Normalizes a shape so its top-left corner is at (0, 0)
 *
 * Translates all coordinates so the minimum row and column are 0,
 * then sorts the coordinates for consistent comparison.
 *
 * @param shape The shape to normalize
 * @return Normalized shape with top-left at origin
 */
Shape normalize(const Shape& shape) {
    if (shape.empty()) return shape;

    // Find minimum row and column
    int min_row = shape[0].first;
    int min_col = shape[0].second;

    for (const auto& [row, col] : shape) {
        min_row = std::min(min_row, row);
        min_col = std::min(min_col, col);
    }

    // Translate to origin and sort
    Shape result;
    result.reserve(shape.size());

    for (const auto& [row, col] : shape) {
        result.emplace_back(row - min_row, col - min_col);
    }

    std::ranges::sort(result);
    return result;
}

/**
 * @brief Rotates a shape 90 degrees clockwise
 *
 * Applies the transformation: (row, col) -> (col, -row)
 *
 * @param shape The shape to rotate
 * @return Rotated and normalized shape
 */
Shape rotate_90(const Shape& shape) {
    Shape result;
    result.reserve(shape.size());

    for (const auto& [row, col] : shape) {
        result.emplace_back(col, -row);
    }

    return normalize(result);
}

/**
 * @brief Flips a shape horizontally
 *
 * Applies the transformation: (row, col) -> (row, -col)
 *
 * @param shape The shape to flip
 * @return Flipped and normalized shape
 */
Shape flip_horizontal(const Shape& shape) {
    Shape result;
    result.reserve(shape.size());

    for (const auto& [row, col] : shape) {
        result.emplace_back(row, -col);
    }

    return normalize(result);
}

/**
 * @brief Gets all unique orientations of a shape (rotations + flips)
 *
 * Generates up to 8 orientations (4 rotations × 2 flip states),
 * but returns only unique ones.
 *
 * @param shape The base shape
 * @return Vector of all unique orientations
 */
std::vector<Shape> get_all_orientations(const Shape& shape) {
    std::set<Shape> unique;
    Shape current = shape;

    // 4 rotations of original
    for (int i = 0; i < 4; i++) {
        unique.insert(normalize(current));
        current = rotate_90(current);
    }

    // Flip and 4 more rotations
    current = flip_horizontal(shape);
    for (int i = 0; i < 4; i++) {
        unique.insert(normalize(current));
        current = rotate_90(current);
    }

    return {unique.begin(), unique.end()};
}

/**
 * @brief Gets the bounding box dimensions of a shape
 *
 * @param shape The shape to measure
 * @return Pair of (height, width)
 */
std::pair<int, int> get_shape_dimensions(const Shape& shape) {
    int max_row = 0;
    int max_col = 0;

    for (const auto& [row, col] : shape) {
        max_row = std::max(max_row, row);
        max_col = std::max(max_col, col);
    }

    return {max_row + 1, max_col + 1};
}

/**
 * @brief Checks if a shape can be placed at a position on the grid
 *
 * Verifies that all cells the shape would occupy are within bounds
 * and currently empty.
 *
 * @param grid The current grid state (true = occupied)
 * @param shape The shape to place
 * @param start_row Starting row position
 * @param start_col Starting column position
 * @return true if the shape can be placed
 */
bool can_place(const std::vector<std::vector<bool>>& grid,
               const Shape& shape, int start_row, int start_col) {
    const int num_rows = static_cast<int>(grid.size());
    const int num_cols = static_cast<int>(grid[0].size());

    return std::ranges::all_of(shape, [&](const auto& offset) {
        const auto& [delta_row, delta_col] = offset;
        const int row = start_row + delta_row;
        const int col = start_col + delta_col;
        return row >= 0 && row < num_rows && col >= 0 && col < num_cols && !grid[row][col];
    });
}

/**
 * @brief Places a shape on the grid
 *
 * @param grid The grid to modify
 * @param shape The shape to place
 * @param start_row Starting row position
 * @param start_col Starting column position
 */
void place_shape(std::vector<std::vector<bool>>& grid,
                 const Shape& shape, const int start_row, const int start_col) {
    for (const auto& [delta_row, delta_col] : shape) {
        grid[start_row + delta_row][start_col + delta_col] = true;
    }
}

/**
 * @brief Removes a shape from the grid
 *
 * @param grid The grid to modify
 * @param shape The shape to remove
 * @param start_row Starting row position
 * @param start_col Starting column position
 */
void remove_shape(std::vector<std::vector<bool>>& grid,
                  const Shape& shape, const int start_row, const int start_col) {
    for (const auto& [delta_row, delta_col] : shape) {
        grid[start_row + delta_row][start_col + delta_col] = false;
    }
}

/**
 * @brief Backtracking solver for the shape packing puzzle
 *
 * Recursively tries to place all shapes on the grid, backtracking
 * when a placement fails.
 *
 * @param grid The current grid state
 * @param all_orientations All possible orientations for each shape type
 * @param shapes_to_place Count of each shape type remaining to place
 * @param shape_idx Current shape type index being processed
 * @return true if a valid packing was found
 */
bool solve(std::vector<std::vector<bool>>& grid,
           const std::vector<std::vector<Shape>>& all_orientations,
           std::vector<int>& shapes_to_place,
           int shape_idx) {
    // Skip shapes with count 0
    while (shape_idx < static_cast<int>(shapes_to_place.size()) &&
           shapes_to_place[shape_idx] == 0) {
        shape_idx++;
    }

    // All shapes placed successfully
    if (shape_idx >= static_cast<int>(shapes_to_place.size())) {
        return true;
    }

    const int num_rows = static_cast<int>(grid.size());
    const int num_cols = static_cast<int>(grid[0].size());

    // Try each orientation of this shape
    for (const Shape& orientation : all_orientations[shape_idx]) {
        auto [shape_height, shape_width] = get_shape_dimensions(orientation);

        // Try each valid position
        for (int row = 0; row <= num_rows - shape_height; row++) {
            for (int col = 0; col <= num_cols - shape_width; col++) {
                if (can_place(grid, orientation, row, col)) {
                    // Place shape and recurse
                    place_shape(grid, orientation, row, col);
                    shapes_to_place[shape_idx]--;

                    if (solve(grid, all_orientations, shapes_to_place, shape_idx)) {
                        return true;
                    }

                    // Backtrack
                    shapes_to_place[shape_idx]++;
                    remove_shape(grid, orientation, row, col);
                }
            }
        }
    }

    return false;
}

std::string solve_part1(const std::vector<std::string>& input) {
    // Parse shapes from input
    std::vector<Shape> base_shapes;
    std::vector<std::vector<Shape>> all_orientations;

    size_t line_idx = 0;

    // Parse shape definitions
    while (line_idx < input.size()) {
        const std::string& line = input[line_idx];

        // Check if this is a shape definition (number followed by colon, no 'x')
        if (line.find(':') != std::string::npos && line.find('x') == std::string::npos) {
            Shape shape;
            line_idx++;  // Move to first row of shape

            int row = 0;
            while (line_idx < input.size() &&
                   !input[line_idx].empty() &&
                   input[line_idx].find(':') == std::string::npos) {
                const std::string& shape_line = input[line_idx];

                for (int col = 0; col < static_cast<int>(shape_line.size()); col++) {
                    if (shape_line[col] == '#') {
                        shape.emplace_back(row, col);
                    }
                }
                row++;
                line_idx++;
            }

            base_shapes.push_back(normalize(shape));
            all_orientations.push_back(get_all_orientations(shape));
        } else if (line.find('x') != std::string::npos && line.find(':') != std::string::npos) {
            // Region definition found, stop parsing shapes
            break;
        } else {
            line_idx++;
        }
    }

    // Parse regions and solve
    int solvable_count = 0;

    while (line_idx < input.size()) {
        const std::string& line = input[line_idx];

        if (line.find('x') != std::string::npos && line.find(':') != std::string::npos) {
            // Parse region: WxH: c0 c1 c2 ...
            const size_t x_pos = line.find('x');
            const size_t colon_pos = line.find(':');

            const int width = std::stoi(line.substr(0, x_pos));
            const int height = std::stoi(line.substr(x_pos + 1, colon_pos - x_pos - 1));

            // Parse shape counts
            const std::string counts_str = line.substr(colon_pos + 1);
            std::istringstream iss(counts_str);
            std::vector<int> counts;
            int count;

            while (iss >> count) {
                counts.push_back(count);
            }

            // Create grid
            std::vector<std::vector<bool>> grid(height, std::vector<bool>(width, false));

            // Make a copy of counts for solving
            std::vector<int> shapes_to_place = counts;

            // Ensure we have orientations for all shapes
            while (all_orientations.size() < counts.size()) {
                all_orientations.emplace_back();
            }

            // Check if total cells needed fits in grid
            int total_cells = 0;
            for (size_t j = 0; j < counts.size(); j++) {
                if (j < base_shapes.size()) {
                    total_cells += counts[j] * static_cast<int>(base_shapes[j].size());
                }
            }

            if (total_cells <= width * height) {
                // Try to solve
                if (solve(grid, all_orientations, shapes_to_place, 0)) {
                    solvable_count++;
                }
            }
        }
        line_idx++;
    }

    return std::to_string(solvable_count);
}

} // namespace aoc::day12
