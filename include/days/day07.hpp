#pragma once

/**
 * @file day07.hpp
 * @brief Day 7: Beam Splitting
 *
 * This puzzle simulates beams traveling through a grid with splitters.
 * Part 1: Count the number of splitter symbols ('^') encountered by beams.
 * Part 2: Count total beams reaching the bottom row after all splits.
 */

#include <string>
#include <vector>

namespace aoc::day07 {

/**
 * @brief Solves part 1 by counting splitter encounters
 * @param input Vector of strings representing the grid ('S' = start, '^' = splitter)
 * @return String representation of the count of splitters hit
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 by counting total beams at the bottom
 * @param input Vector of strings representing the grid
 * @return String representation of total beam count at the bottom row
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day07
