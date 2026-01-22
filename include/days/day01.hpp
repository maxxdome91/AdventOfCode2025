#pragma once

/**
 * @file day01.hpp
 * @brief Day 1: Dial Simulation
 *
 * This puzzle simulates a dial that can be turned left or right.
 * Part 1: Count how many times the dial stops exactly at position 0.
 * Part 2: Count how many times the dial passes through position 0.
 */

#include <string>
#include <vector>

namespace aoc::day01 {

/**
 * @brief A class to simulate a dial that can be turned left or right
 *
 * The dial has 100 positions (0-99) and starts at position 50.
 * It tracks both stops at position 0 and passes through position 0.
 */
class Dial {
    size_t zero_stop_count = 0;  ///< Count of times the dial stopped at position 0
    size_t zero_pass_count = 0;  ///< Count of times the dial passed through position 0
    int dial = 50;               ///< Current position of the dial (0-99)

    /**
     * @brief Internal method to turn the dial to the right
     * @param steps Number of steps to turn right
     */
    void turn_dial_right(size_t steps);

    /**
     * @brief Internal method to turn the dial to the left
     * @param steps Number of steps to turn left
     */
    void turn_dial_left(size_t steps);

public:
    /**
     * @brief Turn the dial to the right by the specified steps
     * @param steps Number of steps to turn right
     */
    void turn_right(size_t steps);

    /**
     * @brief Turn the dial to the left by the specified steps
     * @param steps Number of steps to turn left
     */
    void turn_left(size_t steps);

    /**
     * @brief Get the current position of the dial
     * @return Current dial position (0-99)
     */
    [[nodiscard]] size_t get_position() const;

    /**
     * @brief Get the count of times the dial stopped at position 0
     * @return Number of times the dial stopped at position 0
     */
    [[nodiscard]] size_t get_zero_stop_count() const;

    /**
     * @brief Get the count of times the dial passed through position 0
     * @return Number of times the dial passed through position 0
     */
    [[nodiscard]] size_t get_zero_pass_count() const;
};

/**
 * @brief Parses input directions into a vector of pairs (direction, steps)
 * @param input Vector of strings representing directions (e.g., "R10", "L5")
 * @return Vector of pairs where first is true for right/false for left, second is step count
 */
std::vector<std::pair<bool, int>> parse_directions(const std::vector<std::string>& input);

/**
 * @brief Solves part 1 by counting how many times the dial stops at position 0
 * @param input Vector of strings representing directions
 * @return String representation of the count of zero stops
 */
std::string solve_part1(const std::vector<std::string>& input);

/**
 * @brief Solves part 2 by counting how many times the dial passes through position 0
 * @param input Vector of strings representing directions
 * @return String representation of the count of zero passes
 */
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::day01
