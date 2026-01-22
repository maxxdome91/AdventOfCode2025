/**
 * @file day02.cpp
 * @brief Implementation of Day 2: ID Validation
 */

#include "days/day02.hpp"
#include "utils/string_utils.hpp"

#include <algorithm>
#include <numeric>
#include <string>
#include <vector>

namespace aoc::day02 {

/**
 * @brief Calculates the sum of IDs in the given range that meet part 1 criteria
 *
 * Part 1 criteria: IDs must have even length and consist of two identical halves.
 * For example, "1212" is valid because "12" == "12".
 *
 * @param range Pair of (start, end) defining the inclusive range to check
 * @return Sum of all valid IDs in the range
 */
long sum_of_valid_ids_part1(const std::pair<long, long>& range) {
    long result = 0;

    for (long i = range.first; i <= range.second; ++i) {
        const auto id = std::to_string(i);

        // Skip IDs with odd length (cannot be split into two equal halves)
        if (id.length() % 2 != 0) {
            continue;
        }

        // Check if the first half equals the second half of the ID string
        const auto middle_index = id.length() / 2;
        if (id.substr(0, middle_index) == id.substr(middle_index)) {
            result += i;
        }
    }

    return result;
}

/**
 * @brief Calculates the sum of IDs in the given range that meet part 2 criteria
 *
 * Part 2 criteria: IDs must be divisible into repeating substrings of equal length.
 * For example, "123123" is valid because it consists of "123" repeated twice.
 *
 * @param range Pair of (start, end) defining the inclusive range to check
 * @return Sum of all valid IDs in the range
 */
long sum_of_valid_ids_part2(const std::pair<long, long>& range) {
    long result = 0;

    for (long i = range.first; i <= range.second; ++i) {
        const auto id = std::to_string(i);
        const auto id_length = id.length();

        // Try different substring lengths from 1 up to half the ID length
        for (size_t substring_length = 1; substring_length <= id_length / 2; ++substring_length) {
            // Skip if ID length isn't divisible by the current substring length
            if (id_length % substring_length != 0) {
                continue;
            }

            // Take the first substring as the pattern to compare against
            const auto pattern = id.substr(0, substring_length);
            bool is_valid = true;

            // Check if all subsequent substrings match the pattern
            const size_t num_repetitions = id_length / substring_length;
            for (size_t k = 1; k < num_repetitions; ++k) {
                if (id.substr(k * substring_length, substring_length) != pattern) {
                    is_valid = false;
                    break;
                }
            }

            if (is_valid) {
                result += i;
                break;  // Found a valid pattern, no need to check other lengths
            }
        }
    }

    return result;
}

/**
 * @brief Parses input ranges from comma-separated format
 *
 * Input format: "100-200,300-400,500-600"
 * Each range is inclusive on both ends.
 *
 * @param input_line Single line containing comma-separated ranges
 * @return Vector of (start, end) pairs representing the ranges
 */
std::vector<std::pair<long, long>> parse_ranges(const std::string& input_line) {
    std::vector<std::pair<long, long>> ranges;

    const auto range_strings = utils::split(input_line, ',');
    ranges.reserve(range_strings.size());

    std::ranges::transform(range_strings, std::back_inserter(ranges),
        [](const std::string& range_str) {
            const auto parts = utils::split(range_str, '-');
            return std::make_pair(std::stol(parts[0]), std::stol(parts[1]));
        });

    return ranges;
}

std::string solve_part1(const std::vector<std::string>& input) {
    const auto ranges = parse_ranges(input.at(0));

    // Sum the results from each range
    const long result = std::accumulate(ranges.begin(), ranges.end(), 0L,
        [](const long sum, const std::pair<long, long>& range) {
            return sum + sum_of_valid_ids_part1(range);
        });

    return std::to_string(result);
}

std::string solve_part2(const std::vector<std::string>& input) {
    const auto ranges = parse_ranges(input.at(0));

    // Sum the results from each range
    const long result = std::accumulate(ranges.begin(), ranges.end(), 0L,
        [](const long sum, const std::pair<long, long>& range) {
            return sum + sum_of_valid_ids_part2(range);
        });

    return std::to_string(result);
}

} // namespace aoc::day02
