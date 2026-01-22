/**
 * @file day07.cpp
 * @brief Implementation of Day 7: Beam Splitting
 */

#include "days/day07.hpp"

#include <algorithm>
#include <numeric>
#include <set>
#include <string>
#include <vector>

namespace aoc::day07 {

/**
 * @brief Finds the starting position 'S' in the first row of the grid
 *
 * @param input The grid to search
 * @return Column index of the 'S' character
 */
int find_start_position(const std::vector<std::string>& input) {
    const auto& first_line = input.front();
    const auto it = std::ranges::find(first_line, 'S');
    return static_cast<int>(it - first_line.begin());
}

std::string solve_part1(const std::vector<std::string>& input) {
    std::vector<std::string> grid = input;
    int splitter_count = 0;

    // Track beam positions using a set (allows multiple beams at different columns)
    std::set<int> beam_positions;
    beam_positions.insert(find_start_position(input));

    // Process each row starting from the second row
    for (size_t row = 1; row < input.size(); ++row) {
        std::set<int> new_beam_positions;

        // For each beam position in the current row
        for (int beam_col : beam_positions) {
            if (grid[row][beam_col] == '^') {
                // Splitter encountered: beam splits left and right
                if (beam_col > 0) {
                    grid[row][beam_col - 1] = '|';
                    new_beam_positions.insert(beam_col - 1);
                }
                if (beam_col + 1 < static_cast<int>(grid[row].size())) {
                    grid[row][beam_col + 1] = '|';
                    new_beam_positions.insert(beam_col + 1);
                }
                ++splitter_count;
            } else {
                // No splitter: beam continues straight down
                grid[row][beam_col] = '|';
                new_beam_positions.insert(beam_col);
            }
        }

        beam_positions = std::move(new_beam_positions);
    }

    return std::to_string(splitter_count);
}

std::string solve_part2(const std::vector<std::string>& input) {
    std::vector<std::string> grid = input;

    // 2D array to count how many beams visit each cell
    std::vector<std::vector<long long>> beam_counts(
        input.size(),
        std::vector<long long>(input.front().size(), 0LL)
    );

    // Initialize with one beam at the starting position
    std::set<int> beam_positions;
    const int start_col = find_start_position(input);
    beam_positions.insert(start_col);
    beam_counts[0][start_col] = 1;

    // Process each row starting from the second row
    for (size_t row = 1; row < input.size(); ++row) {
        std::set<int> new_beam_positions;

        // For each beam position in the current row
        for (int beam_col : beam_positions) {
            if (grid[row][beam_col] == '^') {
                // Splitter: beam splits left and right, carrying its count to both
                if (beam_col > 0) {
                    grid[row][beam_col - 1] = '|';
                    beam_counts[row][beam_col - 1] += beam_counts[row - 1][beam_col];
                    new_beam_positions.insert(beam_col - 1);
                }
                if (beam_col + 1 < static_cast<int>(grid[row].size())) {
                    grid[row][beam_col + 1] = '|';
                    beam_counts[row][beam_col + 1] += beam_counts[row - 1][beam_col];
                    new_beam_positions.insert(beam_col + 1);
                }
            } else {
                // No splitter: beam continues straight down with its count
                grid[row][beam_col] = '|';
                beam_counts[row][beam_col] += beam_counts[row - 1][beam_col];
                new_beam_positions.insert(beam_col);
            }
        }

        beam_positions = std::move(new_beam_positions);
    }

    // Sum all beam counts in the last row
    const long long total_beams = std::accumulate(
        beam_counts.back().begin(),
        beam_counts.back().end(),
        0LL
    );

    return std::to_string(total_beams);
}

} // namespace aoc::day07
