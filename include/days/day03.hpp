#pragma once

/**
 * @file day03.hpp
 * @brief Day 3: Joltage Calculation
 *
 * This puzzle involves finding the largest characters in sequences.
 * Part 1: Find the two largest characters in each line and sum their numeric values.
 * Part 2: Find the 12 largest characters in sequence and sum their numeric values.
 */

#include <string>
#include <vector>

namespace aoc::day03 {

/**
 * @brief Solves part 1 by finding two largest characters per line
 * @param input Vector of strings, each containing a sequence of digit characters
 * @return String representation of the sum of two-digit numbers formed
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 by finding twelve largest characters per line
 * @param input Vector of strings, each containing a sequence of digit characters
 * @return String representation of the sum of twelve-digit numbers formed
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day03
