/**
 * @file day04.cpp
 * @brief Implementation of Day 4: Cellular Automaton
 */

#include "days/day04.hpp"

#include <algorithm>
#include <queue>
#include <string>
#include <vector>

namespace aoc::day04 {

/**
 * @brief Counts the number of adjacent cells that are 'alive' (marked with '@')
 *
 * Checks all 8 neighboring positions (horizontal, vertical, and diagonal)
 * around the given coordinates.
 *
 * @param row Row coordinate of the cell to check neighbors for
 * @param col Column coordinate of the cell to check neighbors for
 * @param grid The grid to check
 * @return Number of alive neighbors (0-8)
 */
int count_adjacent_alive(const size_t row, const size_t col, const std::vector<std::string>& grid) {
    const size_t num_rows = grid.size();
    if (num_rows == 0) return 0;
    const size_t num_cols = grid[0].size();

    int count = 0;

    // Check all 8 neighboring cells
    for (int delta_row = -1; delta_row <= 1; ++delta_row) {
        for (int delta_col = -1; delta_col <= 1; ++delta_col) {
            // Skip the cell itself
            if (delta_row == 0 && delta_col == 0) {
                continue;
            }

            const auto neighbor_row = row + delta_row;
            const auto neighbor_col = col + delta_col;

            // Check bounds and if the neighbor is alive
            if (neighbor_row < num_rows && neighbor_col < num_cols &&
                grid[neighbor_row][neighbor_col] == '@') {
                ++count;
            }
        }
    }

    return count;
}

std::string solve_part1(const std::vector<std::string>& input) {
    const size_t num_rows = input.size();
    if (num_rows == 0) return "0";
    const size_t num_cols = input[0].size();

    int result = 0;

    // Count cells that are alive and have fewer than 4 live neighbors
    for (size_t row = 0; row < num_rows; ++row) {
        for (size_t col = 0; col < num_cols; ++col) {
            if (input[row][col] == '@' && count_adjacent_alive(row, col, input) < 4) {
                ++result;
            }
        }
    }

    return std::to_string(result);
}

std::string solve_part2(const std::vector<std::string>& input) {
    const size_t num_rows = input.size();
    if (num_rows == 0) return "0";
    const size_t num_cols = input[0].size();

    // Create a mutable copy of the input grid
    std::vector<std::string> grid;
    grid.resize(num_rows);
    std::ranges::copy(input, grid.begin());

    int total_removed = 0;
    std::queue<std::pair<size_t, size_t>> removal_queue;

    // Simulate removal rounds until no more cells can be removed
    while (true) {
        // Process all cells in the queue (remove them from the grid)
        while (!removal_queue.empty()) {
            const auto [row, col] = removal_queue.front();
            removal_queue.pop();
            grid[row][col] = '.';  // Mark as dead
        }

        // Scan the grid for new cells that qualify for removal
        for (size_t row = 0; row < num_rows; ++row) {
            for (size_t col = 0; col < num_cols; ++col) {
                // If a cell is alive and has fewer than 4 live neighbors, queue for removal
                if (grid[row][col] == '@' && count_adjacent_alive(row, col, grid) < 4) {
                    ++total_removed;
                    removal_queue.emplace(row, col);
                }
            }
        }

        // Exit loop if no more cells to remove
        if (removal_queue.empty()) {
            break;
        }
    }

    return std::to_string(total_removed);
}

} // namespace aoc::day04
