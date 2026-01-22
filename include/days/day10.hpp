#pragma once

/**
 * @file day10.hpp
 * @brief Day 10: Light Machine Puzzle
 *
 * This puzzle involves machines with buttons that toggle indicator lights.
 * Part 1: Find minimum button presses to reach target light configuration (BFS).
 * Part 2: Solve using linear algebra to minimize total button presses.
 */

#include <string>
#include <vector>

namespace aoc::day10 {

/**
 * @brief Solves part 1 using BFS to find minimum button presses
 * @param input Vector of strings, each defining a machine with lights and buttons
 * @return String representation of total minimum presses across all machines
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 using linear algebra for optimal solution
 * @param input Vector of strings, each defining a machine with joltage requirements
 * @return String representation of total minimum presses across all machines
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day10
