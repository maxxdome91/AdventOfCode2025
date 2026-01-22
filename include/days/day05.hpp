#pragma once

/**
 * @file day05.hpp
 * @brief Day 5: Fresh ID Database
 *
 * This puzzle manages ranges of "fresh" IDs using interval merging.
 * Part 1: Count how many individual IDs from a list are within fresh ranges.
 * Part 2: Calculate the total count of all fresh IDs across merged ranges.
 */

#include <string>
#include <vector>

namespace aoc::day05 {

/**
 * @brief Solves part 1 by counting valid individual IDs
 * @param input Vector of strings: range definitions followed by empty line, then IDs to check
 * @return String representation of the count of valid IDs
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 by calculating total fresh IDs in all ranges
 * @param input Vector of strings: range definitions followed by empty line
 * @return String representation of total fresh ID count
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day05
