/**
 * @file day06.cpp
 * @brief Implementation of Day 6: Grid Operations
 */

#include "days/day06.hpp"
#include "utils/string_utils.hpp"

#include <algorithm>
#include <numeric>
#include <ranges>
#include <string>
#include <vector>

namespace aoc::day06 {

/**
 * @brief Transposes a 2D matrix (swaps rows and columns)
 *
 * @param matrix Input 2D vector to transpose
 * @return Transposed matrix where rows become columns and vice versa
 */
[[nodiscard]] std::vector<std::vector<std::string>> transpose(
    const std::vector<std::vector<std::string>>& matrix) {

    if (matrix.empty()) return {};

    const size_t num_rows = matrix.size();
    const size_t num_cols = matrix[0].size();

    // Create a new matrix with dimensions swapped (cols x rows)
    std::vector<std::vector<std::string>> transposed(num_cols, std::vector<std::string>(num_rows));

    // Fill the transposed matrix by swapping indices
    for (size_t row = 0; row < num_rows; ++row) {
        for (size_t col = 0; col < num_cols; ++col) {
            transposed[col][row] = matrix[row][col];
        }
    }

    return transposed;
}

/**
 * @brief Parses operators and their associated column widths from the operator line
 *
 * @param ops_line The line containing operators ('+' or '*') with spacing
 * @return Vector of pairs: (operator character, number of spaces following it)
 */
[[nodiscard]] std::vector<std::pair<char, int>> parse_operators(const std::string& ops_line) {
    std::vector<std::pair<char, int>> operators;
    size_t pos = 0;

    while (pos < ops_line.size()) {
        // Skip leading whitespace
        while (pos < ops_line.size() && std::isspace(ops_line[pos])) {
            ++pos;
        }
        if (pos >= ops_line.size()) break;

        // Check if the current character is an operator
        if (ops_line[pos] != '*' && ops_line[pos] != '+') {
            ++pos;
            continue;
        }

        const char op = ops_line[pos];
        ++pos;

        // Count the number of spaces following the operator
        int space_count = 0;
        while (pos < ops_line.size() && std::isspace(ops_line[pos])) {
            ++space_count;
            ++pos;
        }

        operators.emplace_back(op, space_count);
    }

    return operators;
}

std::string solve_part1(const std::vector<std::string>& input) {
    // Create a grid by splitting each input line by space
    std::vector<std::vector<std::string>> grid;
    grid.reserve(5);

    for (const auto& line : input) {
        grid.push_back(utils::split(line, ' '));
    }

    // Transpose the grid so that columns become rows (for easier processing)
    const auto transposed = transpose(grid);
    size_t result = 0;

    // Process each column (which is now a row after transposition)
    for (const auto& col : transposed) {
        if (col.empty()) continue;

        // Extract the operation from the last element of the column
        // The operation is the last character of the last string
        const char op = col.back().back();

        // Extract numbers from the column, skipping the operation element
        std::vector<long long> numbers;
        numbers.reserve(col.size() - 1);

        for (const auto& str : col | std::views::take(col.size() - 1)) {
            if (!str.empty() && str != "+" && str != "*") {
                numbers.push_back(std::stoll(str));
            }
        }

        // Apply the operation to all numbers
        long long column_result = 0;
        if (op == '+') {
            column_result = std::accumulate(numbers.begin(), numbers.end(), 0LL);
        } else if (op == '*') {
            column_result = std::accumulate(numbers.begin(), numbers.end(), 1LL, std::multiplies{});
        }

        result += column_result;
    }

    return std::to_string(result);
}

std::string solve_part2(const std::vector<std::string>& input) {
    // Parse the operators from the last line of input
    auto operators = parse_operators(input.back());

    // Find the maximum length of the last column in the input grid
    size_t max_last_col_length = 0;
    for (const auto& line : input | std::views::take(4)) {
        size_t length = 0;
        auto it = line.rbegin();

        // Count non-space characters from the end of the line
        while (it != line.rend() && !std::isspace(*it)) {
            ++length;
            ++it;
        }
        max_last_col_length = std::max(max_last_col_length, length);
    }

    // Update the width of the last operator to match the max column length
    if (!operators.empty()) {
        operators.back().second = static_cast<int>(max_last_col_length);
    }

    // Create a grid with 4 rows, parsing based on operator widths
    std::vector<std::vector<std::string>> grid(4);

    for (size_t row = 0; row < 4; ++row) {
        const auto& line = input[row];
        size_t pos = 0;

        // Process the line according to the operator widths
        for (const auto& width : operators | std::views::values) {
            if (pos + width > line.size()) break;

            grid[row].emplace_back(line.substr(pos, width));
            pos += width + 1;  // Move past the extracted substring (+1 for operator char)
        }

        // Clean the last column by removing non-digit and non-space characters
        if (!grid[row].empty()) {
            std::erase_if(grid[row].back(), [](const char c) {
                return !std::isdigit(c) && !std::isspace(c);
            });
        }
    }

    // Transpose the grid to work with columns as rows
    const auto transposed = transpose(grid);
    size_t result = 0;

    // Process each column (now row after transposition)
    for (size_t col_idx = 0; col_idx < transposed.size(); ++col_idx) {
        const auto& col = transposed[col_idx];
        if (col.empty()) continue;

        // Initialize result based on the operation type
        long long column_result = (operators[col_idx].first == '*') ? 1LL : 0LL;

        // Get the number of digit positions to process
        const size_t num_digits = col[0].size();

        for (size_t digit_pos = 0; digit_pos < num_digits; ++digit_pos) {
            // Build the number string from each row at this digit position
            std::string num_str;
            for (const auto& row : col) {
                if (digit_pos < row.size()) {
                    num_str += row[digit_pos];
                }
            }

            // Remove spaces from the constructed number string
            std::erase_if(num_str, ::isspace);
            if (num_str.empty()) continue;

            const long long num = std::stoll(num_str);

            // Apply the operation
            if (operators[col_idx].first == '*') {
                column_result *= num;
            } else {
                column_result += num;
            }
        }

        result += column_result;
    }

    return std::to_string(result);
}

} // namespace aoc::day06
