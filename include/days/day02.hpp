#pragma once

/**
 * @file day02.hpp
 * @brief Day 2: ID Validation
 *
 * This puzzle involves validating IDs based on pattern matching rules.
 * Part 1: Find IDs where the string consists of two identical halves.
 * Part 2: Find IDs that can be divided into repeating substrings.
 */

#include <string>
#include <vector>

namespace aoc::day02 {

/**
 * @brief Solves part 1 by finding IDs with two identical halves
 * @param input Vector of strings containing comma-separated ranges (e.g., "100-200,300-400")
 * @return String representation of the sum of valid IDs
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 by finding IDs divisible into repeating substrings
 * @param input Vector of strings containing comma-separated ranges
 * @return String representation of the sum of valid IDs
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day02
