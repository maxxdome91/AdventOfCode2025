/**
 * @file test_days.cpp
 * @brief Unit tests for all day solutions
 *
 * Tests verify that each day's solution produces the expected results
 * for the actual puzzle inputs.
 */

#include <gtest/gtest.h>

#include "days/day01.hpp"
#include "days/day02.hpp"
#include "days/day03.hpp"
#include "days/day04.hpp"
#include "days/day05.hpp"
#include "days/day06.hpp"
#include "days/day07.hpp"
#include "days/day08.hpp"
#include "days/day09.hpp"
#include "days/day10.hpp"
#include "days/day11.hpp"
#include "days/day12.hpp"
#include "utils/input_handler.hpp"

#include <string>
#include <vector>

/**
 * @brief Helper function to get the absolute path to input files
 *
 * Uses AOC_PROJECT_ROOT defined at compile time in CMakeLists.txt.
 *
 * @param filename Name of the input file (e.g., "day01.txt")
 * @return Full path to the input file
 */
inline std::string get_input_path(const std::string& filename) {
    return std::string(AOC_PROJECT_ROOT) + "/inputs/" + filename;
}

// ============================================================================
// Day 1 Tests
// ============================================================================

TEST(DayTests, Day01) {
    const auto input = aoc::utils::read_input(get_input_path("day01.txt"));

    const std::string part1_result = aoc::day01::solve_part1(input);
    const std::string part2_result = aoc::day01::solve_part2(input);

    EXPECT_EQ(part1_result, "1021");
    EXPECT_EQ(part2_result, "5933");
}

// ============================================================================
// Day 2 Tests
// ============================================================================

TEST(DayTests, Day02) {
    const auto input = aoc::utils::read_input(get_input_path("day02.txt"));

    const std::string part1_result = aoc::day02::solve_part1(input);
    const std::string part2_result = aoc::day02::solve_part2(input);

    EXPECT_EQ(part1_result, "35367539282");
    EXPECT_EQ(part2_result, "45814076230");
}

// ============================================================================
// Day 3 Tests
// ============================================================================

TEST(DayTests, Day03) {
    const auto input = aoc::utils::read_input(get_input_path("day03.txt"));

    const std::string part1_result = aoc::day03::solve_part1(input);
    const std::string part2_result = aoc::day03::solve_part2(input);

    EXPECT_EQ(part1_result, "17229");
    EXPECT_EQ(part2_result, "170520923035051");
}

// ============================================================================
// Day 4 Tests
// ============================================================================

TEST(DayTests, Day04) {
    const auto input = aoc::utils::read_input(get_input_path("day04.txt"));

    const std::string part1_result = aoc::day04::solve_part1(input);
    const std::string part2_result = aoc::day04::solve_part2(input);

    EXPECT_EQ(part1_result, "1384");
    EXPECT_EQ(part2_result, "8013");
}

// ============================================================================
// Day 5 Tests
// ============================================================================

TEST(DayTests, Day05) {
    const auto input = aoc::utils::read_input(get_input_path("day05.txt"));

    const std::string part1_result = aoc::day05::solve_part1(input);
    const std::string part2_result = aoc::day05::solve_part2(input);

    EXPECT_EQ(part1_result, "664");
    EXPECT_EQ(part2_result, "350780324308385");
}

// ============================================================================
// Day 6 Tests
// ============================================================================

TEST(DayTests, Day06) {
    const auto input = aoc::utils::read_input(get_input_path("day06.txt"));

    const std::string part1_result = aoc::day06::solve_part1(input);
    const std::string part2_result = aoc::day06::solve_part2(input);

    EXPECT_EQ(part1_result, "5977759036837");
    EXPECT_EQ(part2_result, "9630000828442");
}

// ============================================================================
// Day 7 Tests
// ============================================================================

TEST(DayTests, Day07) {
    const auto input = aoc::utils::read_input(get_input_path("day07.txt"));

    const std::string part1_result = aoc::day07::solve_part1(input);
    const std::string part2_result = aoc::day07::solve_part2(input);

    EXPECT_EQ(part1_result, "1651");
    EXPECT_EQ(part2_result, "108924003331749");
}

// ============================================================================
// Day 8 Tests
// ============================================================================

TEST(DayTests, Day08) {
    const auto input = aoc::utils::read_input(get_input_path("day08.txt"));

    const std::string part1_result = aoc::day08::solve_part1(input);
    const std::string part2_result = aoc::day08::solve_part2(input);

    EXPECT_EQ(part1_result, "46398");
    EXPECT_EQ(part2_result, "8141888143");
}

// ============================================================================
// Day 9 Tests
// ============================================================================

TEST(DayTests, Day09) {
    const auto input = aoc::utils::read_input(get_input_path("day09.txt"));

    const std::string part1_result = aoc::day09::solve_part1(input);
    const std::string part2_result = aoc::day09::solve_part2(input);

    EXPECT_EQ(part1_result, "4771508457");
    EXPECT_EQ(part2_result, "1539809693");
}

// ============================================================================
// Day 10 Tests
// ============================================================================

TEST(DayTests, Day10) {
    const auto input = aoc::utils::read_input(get_input_path("day10.txt"));

    const std::string part1_result = aoc::day10::solve_part1(input);
    const std::string part2_result = aoc::day10::solve_part2(input);

    EXPECT_EQ(part1_result, "538");
    EXPECT_EQ(part2_result, "20298");
}

// ============================================================================
// Day 11 Tests
// ============================================================================

TEST(DayTests, Day11) {
    const auto input = aoc::utils::read_input(get_input_path("day11.txt"));

    const std::string part1_result = aoc::day11::solve_part1(input);
    const std::string part2_result = aoc::day11::solve_part2(input);

    EXPECT_EQ(part1_result, "791");
    EXPECT_EQ(part2_result, "520476725037672");
}

// ============================================================================
// Day 12 Tests (Day 12 only has one part)
// ============================================================================

TEST(DayTests, Day12) {
    const auto input = aoc::utils::read_input(get_input_path("day12.txt"));

    const std::string part1_result = aoc::day12::solve_part1(input);

    EXPECT_EQ(part1_result, "548");
}
