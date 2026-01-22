#pragma once

/**
 * @file day12.hpp
 * @brief Day 12: Shape Packing Puzzle
 *
 * This puzzle involves packing polyomino shapes into rectangular regions.
 * Part 1: Count how many regions can be completely filled with the given shapes.
 * Note: Day 12 only has one part.
 */

#include <string>
#include <vector>

namespace aoc::day12 {

/**
 * @brief Solves part 1 by counting solvable shape packing puzzles
 * @param input Vector of strings defining shapes and regions to fill
 * @return String representation of the count of solvable regions
 */
std::string solve_part1(const std::vector<std::string>& input);

} // namespace aoc::day12
