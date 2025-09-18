# SystemC FC4SC Coverage Example

This project demonstrates functional coverage analysis for SystemC designs using the FC4SC (Functional Coverage for SystemC) library. It features an 8-bit counter design with comprehensive coverage collection and reporting capabilities.

## Project Overview

The example implements a complete verification environment with:
- **Counter DUT**: An 8-bit up/down counter with load functionality
- **Coverage Model**: Monitors and tracks functional coverage metrics
- **Testbench**: Comprehensive test scenarios including edge cases and random stimulus

## Features

- 8-bit counter with overflow/underflow detection
- Load capability with 4-bit load values
- Comprehensive coverage collection:
  - Enable/disable patterns
  - Up/down counting directions
  - Edge cases (overflow/underflow events)
  - Load operations and values
  - Counter value distributions
- LCOV-based code coverage integration
- Detailed coverage reporting

## Prerequisites

### Required Software
- GCC compiler with C++17 support
- SystemC library (2.3.x or later)
- FC4SC library
- LCOV (optional, for HTML coverage reports)

### Environment Setup

1. **SystemC Installation**
   ```bash
   export SYSTEMC_HOME=/path/to/systemc
   export LD_LIBRARY_PATH=$SYSTEMC_HOME/lib-linux64:$LD_LIBRARY_PATH
   ```

2. **FC4SC Library**
   - The Makefile expects FC4SC at `/home/mike/Tools/Accellera/SystemC/fc4sc`
   - To set up as a submodule:
   ```bash
   make setup-fc4sc
   ```

## Building and Running

### Quick Start
```bash
# Build and run simulation
make run

# Generate coverage report (requires lcov)
make coverage-report

# Or use simple coverage (no lcov needed)
make coverage-simple
```

### Step-by-Step Build Process

1. **Environment Check**
   ```bash
   make check_env
   ```

2. **Build Executable**
   ```bash
   make
   ```

3. **Run Simulation**
   ```bash
   ./fc4sc_counter_test
   ```

4. **Generate Coverage Report**
   ```bash
   # HTML coverage report (requires lcov)
   make coverage-report
   
   # Or simple text coverage (no dependencies)
   make coverage-simple
   ```

## Analyzing Results

### Functional Coverage Report
The simulation automatically prints a comprehensive coverage report showing:
- Enable/disable operation counts
- Up/down counting statistics
- Edge case detection (overflow/underflow events)
- Load operation frequency
- Counter value and load value distributions

### Code Coverage Analysis

#### HTML Coverage Report (requires lcov)
After running `make coverage-report`, open `coverage_html/index.html` in a web browser to view:
- Line coverage percentages
- Branch coverage analysis
- Function coverage metrics
- Detailed source code annotation

#### Simple Coverage Report
Run `make coverage-simple` for basic gcov output showing line and branch coverage percentages for each source file.

#### Installing LCOV
```bash
# Ubuntu/Debian
sudo apt-get install lcov

# RHEL/CentOS/Fedora
sudo yum install lcov  # or dnf install lcov
```

### Example Output
```
============================================================
BASIC COVERAGE REPORT
============================================================
Enable Coverage:
  Enable True:  450 times
  Enable False: 250 times

Direction Coverage:
  Up Count:   380 times
  Down Count: 320 times

Edge Cases:
  Overflow events:  15 times
  Underflow events: 8 times

Load Operations: 16 times
============================================================
```

## Project Structure

```
SystemC_FC2SC_Example/
├── src/
│   ├── counter.h           # Counter module interface
│   ├── counter.cpp         # Counter implementation
│   ├── coverage_model.h    # Coverage collection interface
│   ├── coverage_model.cpp  # Coverage implementation
│   └── counter_tb.cpp      # Testbench with test scenarios
├── Makefile               # Build configuration
└── README.md             # This file
```

## Test Scenarios

The testbench includes:
1. **Basic Functionality**: Reset and normal counting operations
2. **Full Range Testing**: Count through all possible values
3. **Direction Changes**: Up and down counting patterns
4. **Load Operations**: Testing all 4-bit load values (0-15)
5. **Enable Patterns**: Various enable/disable sequences
6. **Edge Cases**: Forced overflow and underflow conditions
7. **Random Stimulus**: Pseudo-random test patterns

## Cleaning Up

```bash
make clean  # Remove all build artifacts and coverage files
```

## Troubleshooting

- **SystemC not found**: Ensure `SYSTEMC_HOME` is properly set
- **FC4SC not found**: Check FC4SC installation path in Makefile
- **lcov not found**: Install lcov or use `make coverage-simple` instead
- **Coverage generation fails**: Ensure the simulation ran successfully first
- **No .gcda files**: Make sure to run `make run` before generating coverage
