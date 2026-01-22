/**
 * @file day05.cpp
 * @brief Implementation of Day 5: Fresh ID Database
 */

#include "days/day05.hpp"
#include "utils/string_utils.hpp"

#include <set>
#include <string>
#include <vector>

namespace aoc::day05 {

/**
 * @brief Database class to manage ranges of "fresh" IDs
 *
 * Uses a set of pairs to store non-overlapping ranges, automatically
 * merging adjacent or overlapping ranges when new ones are added.
 */
class Database {
public:
    /// Set of pairs representing inclusive ranges [start, end] of fresh IDs
    std::set<std::pair<size_t, size_t>> fresh_ids;

    /**
     * @brief Adds a new ID range to the database, merging with existing overlapping ranges
     *
     * After insertion, scans for overlapping or adjacent ranges and merges them.
     * Two ranges [a,b] and [c,d] are merged if b >= c-1 (adjacent or overlapping).
     *
     * @param range_to_add The inclusive range [start, end] to add
     */
    void add_range(const std::pair<size_t, size_t>& range_to_add) {
        fresh_ids.insert(range_to_add);

        // Merge overlapping or adjacent ranges
        auto it = fresh_ids.begin();
        while (it != fresh_ids.end()) {
            auto next_it = std::next(it);

            // Check if current and next ranges can be merged
            if (next_it != fresh_ids.end() && it->second >= next_it->first - 1) {
                // Create merged range with minimum start and maximum end
                std::pair<size_t, size_t> merged = {
                    it->first,
                    std::max(it->second, next_it->second)
                };

                // Remove both original ranges and insert the merged one
                fresh_ids.erase(it);
                fresh_ids.erase(next_it);
                fresh_ids.insert(merged);

                // Reset iteration since set structure changed
                it = fresh_ids.begin();
            } else {
                ++it;
            }
        }
    }

    /**
     * @brief Checks if a given ID falls within any of the stored ranges
     *
     * Uses the ordered nature of the set for early termination.
     *
     * @param id The ID to check
     * @return true if the ID is within a fresh range, false otherwise
     */
    [[nodiscard]] bool is_valid_id(const size_t id) const {
        for (const auto& [range_start, range_end] : fresh_ids) {
            if (id < range_start) {
                // Since set is ordered, if id < current start, it won't be in later ranges
                return false;
            }
            if (id <= range_end) {
                // id is between range_start and range_end (inclusive)
                return true;
            }
        }
        return false;
    }

    /**
     * @brief Calculates the total count of fresh IDs across all ranges
     * @return Total number of fresh IDs
     */
    [[nodiscard]] size_t get_total_fresh_count() const {
        size_t total = 0;
        for (const auto& [range_start, range_end] : fresh_ids) {
            total += (range_end - range_start) + 1;
        }
        return total;
    }
};

std::string solve_part1(const std::vector<std::string>& input) {
    int valid_count = 0;
    Database db;
    bool filling_complete = false;

    for (const auto& line : input) {
        if (line.empty()) {
            // Empty line indicates the end of range definitions
            filling_complete = true;
            continue;
        }

        if (!filling_complete) {
            // Still reading range definitions (before the empty line)
            const auto parts = utils::split(line, '-');
            db.add_range({
                static_cast<size_t>(utils::to_ll(parts[0])),
                static_cast<size_t>(utils::to_ll(parts[1]))
            });
        } else {
            // After the empty line, check individual IDs
            if (db.is_valid_id(static_cast<size_t>(utils::to_ll(line)))) {
                ++valid_count;
            }
        }
    }

    return std::to_string(valid_count);
}

std::string solve_part2(const std::vector<std::string>& input) {
    Database db;
    bool filling_complete = false;

    for (const auto& line : input) {
        if (line.empty()) {
            // Empty line indicates the end of range definitions
            filling_complete = true;
            continue;
        }

        if (!filling_complete) {
            // Still reading range definitions
            const auto parts = utils::split(line, '-');
            db.add_range({
                static_cast<size_t>(utils::to_ll(parts[0])),
                static_cast<size_t>(utils::to_ll(parts[1]))
            });
        } else {
            // After ranges are defined, calculate total fresh IDs
            return std::to_string(db.get_total_fresh_count());
        }
    }

    // If no empty line was found, still return the total
    return std::to_string(db.get_total_fresh_count());
}

} // namespace aoc::day05
