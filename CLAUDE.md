# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Common Development Commands

### Building and Running
- `make` - Build the fc4sc_counter_test executable
- `make run` - Build and run the simulation
- `make clean` - Clean all build artifacts and coverage files

### Coverage Analysis
- `make coverage-report` - Generate LCOV coverage report (requires prior run)
- Coverage report output: `coverage_html/index.html`

### Environment Setup
- Requires `SYSTEMC_HOME` environment variable to be set
- FC4SC library path is hardcoded to `/home/mike/Tools/Accellera/SystemC/fc4sc`
- Use `make setup-fc4sc` to add FC4SC as a git submodule if needed

## Architecture Overview

This is a SystemC-based functional coverage example using the FC4SC (Functional Coverage for SystemC) library. The project demonstrates coverage-driven verification of a simple counter design.

### Core Components

#### Counter Module (`src/counter.h`, `src/counter.cpp`)
- 8-bit up/down counter with load capability
- Ports: clk, reset, enable, up_down, load_value (4-bit), load, count (8-bit), overflow, underflow, max_count
- Two processes: `counter_process` (clocked logic) and `output_process` (combinational outputs)

#### Coverage Model (`src/coverage_model.h`, `src/coverage_model.cpp`)
- Monitors counter behavior and collects coverage statistics
- Tracks: enable patterns, direction changes, edge cases (overflow/underflow), load operations, value distributions
- Provides detailed coverage reporting via `print_coverage_report()`

#### Testbench (`src/counter_tb.cpp`)
- Comprehensive test sequence including basic functionality, edge cases, and random stimulus
- Instantiates both DUT and coverage model with identical signal connections
- Clock generation at 10ns period (5ns half-period)

### Signal Flow
All signals are connected between testbench, DUT, and coverage model in parallel. The coverage model passively observes DUT behavior without affecting the simulation.

### Dependencies
- SystemC library (C++17 standard)
- FC4SC functional coverage library
- LCOV for coverage report generation
- GCC with coverage flags support