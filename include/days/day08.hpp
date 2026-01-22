#pragma once

/**
 * @file day08.hpp
 * @brief Day 8: 3D Point Clustering
 *
 * This puzzle involves clustering 3D points based on distance.
 * Part 1: Connect 1000 closest point pairs and find product of 3 largest clusters.
 * Part 2: Find the edge that unites all points into one cluster.
 */

#include <string>
#include <vector>

namespace aoc::day08 {

/**
 * @brief Solves part 1 by finding product of three largest cluster sizes
 * @param input Vector of strings, each containing "x,y,z" coordinates
 * @return String representation of the product of three largest cluster sizes
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 by finding the unifying edge
 * @param input Vector of strings, each containing "x,y,z" coordinates
 * @return String representation of the product of x-coordinates of the unifying edge endpoints
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day08
