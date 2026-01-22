#pragma once

/**
 * @file day09.hpp
 * @brief Day 9: Rectangle Finding
 *
 * This puzzle involves finding rectangles within a polygon defined by points.
 * Part 1: Find the largest rectangle that can be formed by any two points.
 * Part 2: Find the largest rectangle where all tiles are valid (inside polygon).
 */

#include <string>
#include <vector>

namespace aoc::day09 {

/**
 * @brief Solves part 1 by finding the largest possible rectangle area
 * @param input Vector of strings, each containing "x,y" coordinates
 * @return String representation of the largest rectangle area
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 by finding the largest valid rectangle within the polygon
 * @param input Vector of strings defining polygon vertices as "x,y" coordinates
 * @return String representation of the largest valid rectangle area
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day09
