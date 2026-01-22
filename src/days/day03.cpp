/**
 * @file day03.cpp
 * @brief Implementation of Day 3: Joltage Calculation
 */

#include "days/day03.hpp"
#include "utils/string_utils.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace aoc::day03 {

std::string solve_part1(const std::vector<std::string>& input) {
    int result = 0;

    for (const auto& line : input) {
        // Find the index of the first largest character in the line
        // We search up to (end - 1) to ensure there's at least one character remaining
        const auto first_index = std::ranges::max_element(line.begin(), line.end() - 1) - line.begin();

        // Find the index of the second-largest character in the remaining portion
        // Starting from the position after the first found character
        const auto second_index = std::ranges::max_element(
            line.begin() + first_index + 1, line.end()) - line.begin();

        // Create a two-character string from the found characters
        const std::string joltage{line.at(first_index), line.at(second_index)};

        // Convert the string to integer and add to result
        result += utils::to_int(joltage);
    }

    return std::to_string(result);
}

std::string solve_part2(const std::vector<std::string>& input) {
    long long result = 0;

    for (const auto& line : input) {
        std::vector<int> found_indices;  // Store indices of the largest characters found
        found_indices.reserve(12);

        // Find 12 largest characters in sequence
        // Each iteration finds the largest character in the remaining portion of the line
        for (int i = 0; i < 12; ++i) {
            // Calculate the starting position for the search:
            // - For first iteration (i=0): start from beginning
            // - For subsequent iterations: start after the previously found character
            const auto search_start = (i != 0) ? (found_indices[i - 1] + 1) : 0;

            // Calculate the ending position for the search:
            // We need to leave enough characters for the remaining digits
            // (11 - i) characters must remain after this one
            const auto search_end = line.end() - (11 - i);

            // Find the largest character in the search range
            const auto index = std::ranges::max_element(
                line.begin() + search_start, search_end) - line.begin();

            found_indices.push_back(static_cast<int>(index));
        }

        // Build the joltage string from characters at the found indices
        std::string joltage;
        joltage.reserve(12);
        for (const auto& index : found_indices) {
            joltage += line.at(index);
        }

        // Convert the 12-digit string to long long and add to result
        result += utils::to_ll(joltage);
    }

    return std::to_string(result);
}

} // namespace aoc::day03
