#pragma once

/**
 * @file day04.hpp
 * @brief Day 4: Cellular Automaton
 *
 * This puzzle simulates a cellular automaton on a grid.
 * Part 1: Count alive cells ('@') with fewer than 4 live neighbors.
 * Part 2: Simulate removal of cells until no more can be removed.
 */

#include <string>
#include <vector>

namespace aoc::day04 {

/**
 * @brief Solves part 1 by counting alive cells with fewer than 4 neighbors
 * @param input Vector of strings representing the grid ('@' = alive, '.' = dead)
 * @return String representation of the count of qualifying cells
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 by simulating iterative cell removal
 * @param input Vector of strings representing the initial grid state
 * @return String representation of total cells removed during simulation
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day04
