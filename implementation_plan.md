# Advent of Code 2025 Implementation Plan

## Phase 1: Project Setup (Code Mode Required)
1. **Directory Structure Creation**
   - Create `include/utils/` and `include/days/` directories
   - Create `src/utils/` and `src/days/` directories
   - Create `inputs/` and `tests/` directories

2. **CMake Configuration**
   - Update root CMakeLists.txt for C++23, proper include directories
   - Create tests/CMakeLists.txt for Google Test integration
   - Set up executable targets for main and tests

3. **Utility Implementation**
   - Input handler for reading puzzle inputs
   - String utilities for common operations
   - Math utilities for frequent calculations

## Phase 2: Day Templates
4. **Base Day Template**
   - Create header template with solve_part1() and solve_part2()
   - Implement source template with input loading
   - Create empty input files for each day

## Phase 3: Core Functionality
5. **Main Entry Point**
   - CLI argument parsing for day selection
   - Timer and performance measurement
   - Result formatting and output

6. **Testing Framework**
   - Google Test setup for utilities
   - Test cases for each day's solution
   - Performance benchmarking

## Phase 4: Documentation
7. **Usage Documentation**
   - Build and run instructions
   - Day-by-day implementation notes
   - Architecture overview

## Implementation Details

### CMakeLists.txt Updates
```cmake
cmake_minimum_required(VERSION 3.20)
project(AdventOfCode2025)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Source files
file(GLOB SOURCES "src/*.cpp" "src/utils/*.cpp" "src/days/*.cpp")

# Executable
add_executable(aoc2025 ${SOURCES} main.cpp)

# Enable compile commands for LSP
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
```

### Day Template Structure
```cpp
// dayXX.hpp
#pragma once
#include <string>
#include <vector>

namespace aoc::dayXX {

std::string solve_part1(const std::vector<std::string>& input);
std::string solve_part2(const std::vector<std::string>& input);

} // namespace aoc::dayXX
```

### Main Program Flow
1. Parse command line arguments for day selection
2. Load input file for selected day
3. Execute part 1 solution
4. Execute part 2 solution
5. Display results with timing information

## Next Steps
Switch to Code mode to implement this architecture.