# Advent of Code 2025 Project Architecture

## Overview
This project will solve all 12 days of Advent of Code 2025 puzzles using modern C++23 with a clean, modular architecture.

## Project Structure

```
AdventOfCode2025/
├── CMakeLists.txt
├── include/
│   ├── utils/                # Common utilities
│   │   ├── input_handler.hpp
│   │   ├── string_utils.hpp
│   │   └── math_utils.hpp
│   └── days/                # Day-specific headers
│       ├── day01.hpp
│       ├── day02.hpp
│       ...
│       └── day12.hpp
├── src/
│   ├── main.cpp             # Main entry point
│   ├── utils/               # Utility implementations
│   │   ├── input_handler.cpp
│   │   ├── string_utils.cpp
│   │   └── math_utils.cpp
│   └── days/               # Day-specific implementations
│       ├── day01.cpp
│       ├── day02.cpp
│       ...
│       └── day12.cpp
├── inputs/                  # Input files for each day
│   ├── day01.txt
│   ├── day02.txt
│   ...
│   └── day12.txt
├── tests/                   # Unit tests
│   ├── CMakeLists.txt
│   ├── test_utils.cpp
│   └── test_days.cpp
└── docs/                    # Documentation
    └── architecture.md
```

## Key Design Principles

1. **Modularity**: Each day is self-contained with its own header/source files
2. **Testability**: Unit tests for utilities and day solutions
3. **Input Handling**: Standardized input loading system
4. **Modern C++**: C++23 features, RAII, smart pointers
5. **Error Handling**: Proper exception handling and validation

## Component Details

### Main Entry Point
- `main.cpp` will provide a CLI interface to run specific days
- Command line arguments to select which day to run
- Option to run all days sequentially

### Day Structure
Each day (day01-day12) will have:
- Header file with solution interface
- Source file with implementation
- Input file in `inputs/` directory
- Two main functions: `solve_part1()` and `solve_part2()`

### Utility Components
- **Input Handler**: Load and parse input files
- **String Utils**: Common string operations
- **Math Utils**: Mathematical helper functions

### Build System
- CMake with C++23 standard
- Separate targets for main executable and tests
- Proper include directories and linking

## Implementation Plan

1. Create directory structure
2. Set up CMake configuration
3. Implement utility functions
4. Create day templates
5. Add input handling
6. Implement testing framework
7. Document usage and architecture