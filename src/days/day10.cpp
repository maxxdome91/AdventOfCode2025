/**
 * @file day10.cpp
 * @brief Implementation of Day 10: Light Machine Puzzle
 */

#include "days/day10.hpp"

#include <algorithm>
#include <cmath>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

namespace aoc::day10 {

/**
 * @brief Represents a machine with buttons that toggle indicator lights
 *
 * Each machine has:
 * - A target state (which lights should be on)
 * - Multiple buttons, each toggling specific lights
 * - Joltage values for part 2 calculations
 */
class Machine {
public:
    uint64_t target_state;                       ///< Bitmask of target light configuration
    std::vector<uint64_t> button_masks;          ///< Bitmask for each button's effect
    std::vector<std::vector<int>> button_vectors; ///< Vector representation for linear algebra
    std::vector<int> joltage;                    ///< Joltage requirements for part 2
    int num_lights;                              ///< Number of indicator lights

    /**
     * @brief Constructs a Machine from an input string
     *
     * Input format: "[##.#.] (0,1) (2,3) {1,2,3,4}"
     * - [##.#.] defines target state (# = on, . = off)
     * - (0,1) defines a button that toggles lights 0 and 1
     * - {1,2,3,4} defines joltage requirements
     *
     * @param input The input string defining the machine
     */
    explicit Machine(const std::string& input) {
        // Parse indicator light target state
        const size_t start = input.find('[');
        const size_t end = input.find(']', start);
        const std::string indicator_str = input.substr(start + 1, end - start - 1);

        num_lights = static_cast<int>(indicator_str.size());
        target_state = 0;

        for (int i = 0; i < num_lights; ++i) {
            if (indicator_str[i] == '#') {
                target_state |= (1ULL << i);
            }
        }

        // Parse buttons and costs
        const std::string buttons_part = input.substr(end + 1);
        std::istringstream iss(buttons_part);
        std::string token;

        while (iss >> token) {
            if (token[0] == '(' && token.back() == ')') {
                // Parse button definition
                uint64_t button_mask = 0;
                std::vector<int> button_vector(num_lights, 0);

                const std::string nums = token.substr(1, token.size() - 2);
                std::istringstream num_stream(nums);
                std::string num_str;

                while (std::getline(num_stream, num_str, ',')) {
                    if (!num_str.empty()) {
                        const int idx = std::stoi(num_str);
                        if (idx < num_lights) {
                            button_mask |= (1ULL << idx);
                            button_vector[idx] = 1;
                        }
                    }
                }

                button_masks.push_back(button_mask);
                button_vectors.push_back(button_vector);
            } else if (token[0] == '{') {
                // Parse joltage costs
                const std::string costs_str = token.substr(1, token.size() - 2);
                std::istringstream cost_stream(costs_str);
                std::string cost_str;

                while (std::getline(cost_stream, cost_str, ',')) {
                    if (!cost_str.empty()) {
                        joltage.push_back(std::stoi(cost_str));
                    }
                }
                break;  // Costs are the last element
            }
        }
    }
};

/**
 * @brief Finds minimum button presses to reach target state using BFS
 *
 * Uses breadth-first search to explore all possible button combinations,
 * tracking visited states to avoid redundant exploration.
 *
 * @param machine The machine to solve
 * @return Minimum number of button presses, or -1 if no solution
 */
int find_min_button_presses(const Machine& machine) {
    std::unordered_set<uint64_t> visited;
    std::queue<std::pair<uint64_t, uint64_t>> queue;  // (current_state, pressed_mask)

    constexpr uint64_t initial_state = 0;   // All lights off
    constexpr uint64_t initial_pressed = 0; // No buttons pressed

    queue.emplace(initial_state, initial_pressed);
    visited.insert(initial_state);

    int presses = 0;

    while (!queue.empty()) {
        const size_t level_size = queue.size();

        for (size_t i = 0; i < level_size; ++i) {
            auto [current_state, pressed_mask] = queue.front();
            queue.pop();

            // Check if we've reached the target
            if (current_state == machine.target_state) {
                return presses;
            }

            // Try pressing each button that hasn't been pressed yet
            for (size_t j = 0; j < machine.button_masks.size(); ++j) {
                const uint64_t button_bit = (1ULL << j);

                if ((pressed_mask & button_bit) == 0) {
                    // Button not pressed yet
                    const uint64_t new_state = current_state ^ machine.button_masks[j];
                    const uint64_t new_pressed = pressed_mask | button_bit;

                    if (!visited.contains(new_state)) {
                        visited.insert(new_state);
                        queue.emplace(new_state, new_pressed);
                    }
                }
            }
        }
        presses++;
    }

    return -1;  // No solution found
}

/**
 * @brief Solves the linear system Ax = b for non-negative integers
 *
 * Uses Gaussian elimination to solve the system, then searches for
 * non-negative integer solutions that minimize the sum of x values.
 *
 * @param machine The machine containing the linear system
 * @return Minimum sum of button presses, or -1 if no solution
 */
long long solve_linear_system(const Machine& machine) {
    const int num_equations = machine.num_lights;
    const size_t num_variables = machine.button_vectors.size();

    // Build augmented matrix [A | b]
    std::vector<std::vector<double>> matrix(num_equations, std::vector<double>(num_variables + 1));

    for (int i = 0; i < num_equations; ++i) {
        for (size_t j = 0; j < num_variables; ++j) {
            matrix[i][j] = static_cast<double>(machine.button_vectors[j][i]);
        }
        matrix[i][num_variables] = static_cast<double>(machine.joltage[i]);
    }

    // Gaussian elimination to Row Echelon Form
    int pivot_row = 0;
    std::vector<int> pivot_col_to_row(num_variables, -1);
    std::vector<int> col_is_pivot(num_variables, false);
    std::vector<size_t> free_vars;

    for (size_t col = 0; col < num_variables && pivot_row < num_equations; ++col) {
        // Find pivot
        int selected = -1;
        for (int row = pivot_row; row < num_equations; ++row) {
            if (std::abs(matrix[row][col]) > 1e-9) {
                selected = row;
                break;
            }
        }

        if (selected == -1) {
            free_vars.push_back(col);
            continue;
        }

        // Swap rows
        std::swap(matrix[pivot_row], matrix[selected]);
        col_is_pivot[col] = true;
        pivot_col_to_row[col] = pivot_row;

        // Normalize row
        const double divisor = matrix[pivot_row][col];
        for (size_t j = col; j <= num_variables; ++j) {
            matrix[pivot_row][j] /= divisor;
        }

        // Eliminate other rows
        for (int row = 0; row < num_equations; ++row) {
            if (row != pivot_row && std::abs(matrix[row][col]) > 1e-9) {
                const double multiplier = matrix[row][col];
                for (size_t j = col; j <= num_variables; ++j) {
                    matrix[row][j] -= multiplier * matrix[pivot_row][j];
                }
            }
        }
        pivot_row++;
    }

    // Identify remaining free variables
    for (size_t col = 0; col < num_variables; ++col) {
        if (!col_is_pivot[col]) {
            bool already_added = false;
            for (const size_t fv : free_vars) {
                if (fv == col) {
                    already_added = true;
                    break;
                }
            }
            if (!already_added) {
                free_vars.push_back(col);
            }
        }
    }

    // Check consistency of rows with no pivots
    for (int row = pivot_row; row < num_equations; ++row) {
        if (std::abs(matrix[row][num_variables]) > 1e-5) {
            return -1;  // Inconsistent system
        }
    }

    long long min_total_presses = -1;

    // Recursive search for non-negative integer solutions
    auto search = [&](auto&& self, const size_t fv_idx,
                      std::vector<long long>& current_x) -> void {
        if (fv_idx == free_vars.size()) {
            std::vector<long long> full_solution = current_x;
            bool possible = true;

            // Back-substitute to find pivot variable values
            for (int j = static_cast<int>(num_variables) - 1; j >= 0; --j) {
                if (col_is_pivot[j]) {
                    const int row = pivot_col_to_row[j];
                    double val = matrix[row][num_variables];

                    for (size_t f = 0; f < num_variables; ++f) {
                        if (!col_is_pivot[f]) {
                            val -= matrix[row][f] * static_cast<double>(full_solution[f]);
                        }
                    }

                    if (val < -1e-5) {
                        possible = false;
                        break;
                    }

                    const auto int_val = static_cast<long long>(std::round(val));
                    if (std::abs(val - static_cast<double>(int_val)) > 1e-5) {
                        possible = false;
                        break;
                    }

                    full_solution[j] = int_val;
                }
            }

            if (possible) {
                long long sum = 0;
                for (const auto x : full_solution) {
                    sum += x;
                }
                if (min_total_presses == -1 || sum < min_total_presses) {
                    min_total_presses = sum;
                }
            }
            return;
        }

        const size_t var_idx = free_vars[fv_idx];
        // Heuristic bound for search
        for (long long val = 0; val <= 200; ++val) {
            current_x[var_idx] = val;
            self(self, fv_idx + 1, current_x);
        }
    };

    std::vector<long long> x(num_variables, 0);
    search(search, 0, x);

    return min_total_presses;
}

std::string solve_part1(const std::vector<std::string>& input) {
    std::vector<Machine> machines;
    machines.reserve(input.size());

    for (const auto& line : input) {
        machines.emplace_back(line);
    }

    int total_presses = 0;
    for (const auto& machine : machines) {
        total_presses += find_min_button_presses(machine);
    }

    return std::to_string(total_presses);
}

std::string solve_part2(const std::vector<std::string>& input) {
    std::vector<Machine> machines;
    machines.reserve(input.size());

    for (const auto& line : input) {
        machines.emplace_back(line);
    }

    long long total_presses = 0;
    for (Machine& machine : machines) {
        const long long presses = solve_linear_system(machine);
        if (presses != -1) {
            total_presses += presses;
        }
    }

    return std::to_string(total_presses);
}

} // namespace aoc::day10
