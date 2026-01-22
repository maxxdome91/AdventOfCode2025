/**
 * @file day01.cpp
 * @brief Implementation of Day 1: Dial Simulation
 */

#include "days/day01.hpp"
#include "utils/string_utils.hpp"

#include <charconv>
#include <string>
#include <vector>

namespace aoc::day01 {

// ============================================================================
// Dial Class Implementation
// ============================================================================

void Dial::turn_dial_right(size_t steps) {
    // Handle full rotations when steps exceed 100
    if (steps >= 100) {
        zero_pass_count += steps / 100;
        steps %= 100;
    }

    dial += static_cast<int>(steps);

    // Wrap around if the dial exceeds 99 (positions are 0-99)
    if (dial >= 100) {
        dial -= 100;
        zero_pass_count++;  // Passed through 0 when wrapping
    }

    // Check if we stopped exactly at position 0
    if (dial == 0) {
        zero_stop_count++;
    }
}

void Dial::turn_dial_left(size_t steps) {
    // Handle full rotations when steps exceed 100
    if (steps >= 100) {
        zero_pass_count += steps / 100;
        steps %= 100;
    }

    const int previous_position = dial;
    dial -= static_cast<int>(steps);

    // Wrap around if the dial goes below 0
    if (dial < 0) {
        dial += 100;
        // Only count as passing through 0 if we weren't already at 0
        if (previous_position != 0) {
            zero_pass_count++;
        }
    }

    // Check if we stopped exactly at position 0
    if (dial == 0) {
        zero_pass_count++;
        zero_stop_count++;
    }
}

void Dial::turn_right(const size_t steps) {
    turn_dial_right(steps);
}

void Dial::turn_left(const size_t steps) {
    turn_dial_left(steps);
}

[[nodiscard]] size_t Dial::get_position() const {
    return dial;
}

[[nodiscard]] size_t Dial::get_zero_stop_count() const {
    return zero_stop_count;
}

[[nodiscard]] size_t Dial::get_zero_pass_count() const {
    return zero_pass_count;
}

// ============================================================================
// Helper Functions
// ============================================================================

std::vector<std::pair<bool, int>> parse_directions(const std::vector<std::string>& input) {
    std::vector<std::pair<bool, int>> directions;
    directions.reserve(input.size());

    for (const std::string& line : input) {
        // Validate input format: must start with 'L' or 'R'
        if (line.empty() || (line[0] != 'L' && line[0] != 'R')) {
            throw std::invalid_argument("Invalid direction: " + line);
        }

        // Extract the numeric part after the direction character
        std::string_view num_part(line.c_str() + 1);
        if (num_part.empty()) {
            throw std::invalid_argument("Invalid direction format: " + line);
        }

        // Parse the number using std::from_chars for better performance
        int value = 0;
        auto [ptr, ec] = std::from_chars(num_part.data(), num_part.data() + num_part.size(), value);
        if (ec != std::errc{}) {
            throw std::invalid_argument("Invalid number in direction: " + line);
        }

        // Store as pair: true for right ('R'), false for left ('L')
        directions.emplace_back(line[0] == 'R', value);
    }

    return directions;
}

// ============================================================================
// Solution Functions
// ============================================================================

std::string solve_part1(const std::vector<std::string>& input) {
    Dial dial{};
    const auto directions = parse_directions(input);

    for (const auto& [is_right, steps] : directions) {
        if (is_right) {
            dial.turn_right(steps);
        } else {
            dial.turn_left(steps);
        }
    }

    return std::to_string(dial.get_zero_stop_count());
}

std::string solve_part2(const std::vector<std::string>& input) {
    Dial dial{};
    const auto directions = parse_directions(input);

    for (const auto& [is_right, steps] : directions) {
        if (is_right) {
            dial.turn_right(steps);
        } else {
            dial.turn_left(steps);
        }
    }

    return std::to_string(dial.get_zero_pass_count());
}

} // namespace aoc::day01
