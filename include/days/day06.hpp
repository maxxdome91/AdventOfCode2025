#pragma once

/**
 * @file day06.hpp
 * @brief Day 6: Grid Operations
 *
 * This puzzle involves performing arithmetic operations on transposed grid columns.
 * Part 1: Parse a grid, transpose it, and apply operations (+ or *) to each column.
 * Part 2: Parse with variable-width columns based on operator spacing.
 */

#include <string>
#include <vector>

namespace aoc::day06 {

/**
 * @brief Solves part 1 by applying operations to transposed grid columns
 * @param input Vector of strings representing the grid with operations in the last row
 * @return String representation of the sum of all column operation results
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 with variable-width column parsing
 * @param input Vector of strings with variable-width columns and operators
 * @return String representation of the sum of all column operation results
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day06
