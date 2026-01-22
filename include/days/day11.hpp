#pragma once

/**
 * @file day11.hpp
 * @brief Day 11: Graph Path Counting
 *
 * This puzzle involves counting paths through a directed graph.
 * Part 1: Count all paths from "you" to "out" using DFS with memoization.
 * Part 2: Find the maximum path count through specific intermediate nodes.
 */

#include <string>
#include <vector>

namespace aoc::day11 {

/**
 * @brief Solves part 1 by counting paths from "you" to "out"
 * @param input Vector of strings defining graph edges as "node: neighbor1 neighbor2 ..."
 * @return String representation of the total path count
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 by finding maximum paths through intermediate nodes
 * @param input Vector of strings defining graph edges
 * @return String representation of the maximum path count through required nodes
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day11
