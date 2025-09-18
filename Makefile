# FC4SC Counter Example Makefile

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -DSC_INCLUDE_DYNAMIC_PROCESSES

# SystemC paths (using your environment variables)
#SYSTEMC_HOME = $(shell echo $SYSTEMC_HOME)
SYSTEMC_HOME ?= $(SYSTEMC_HOME)
SYSTEMC_INC = $(SYSTEMC_HOME)/include
SYSTEMC_LIB = $(SYSTEMC_HOME)/lib-linux64

# FC4SC paths
FC4SC_HOME = /home/mike/Tools/Accellera/SystemC/fc4sc
FC4SC_INC = $(FC4SC_HOME)/includes
FC4SC_SRC = $(FC4SC_HOME)/src

# Coverage flags
COVERAGE_FLAGS = --coverage -fprofile-arcs -ftest-coverage

# Include paths
INCLUDES = -I$(SYSTEMC_INC) -I$(FC4SC_INC) -I./src

# Library paths and libraries
LDFLAGS = -L$(SYSTEMC_LIB) -lsystemc -lm -lpthread
LDFLAGS += $(COVERAGE_FLAGS)

# Source files
COUNTER_SRCS = src/counter.cpp src/coverage_model.cpp src/counter_tb.cpp

# Object files
COUNTER_OBJS = $(COUNTER_SRCS:.cpp=.o)

# Target executable
TARGET = fc4sc_counter_test

# Default target
all: check_env $(TARGET)

# Check environment
check_env:
	@if [ -z "$(SYSTEMC_HOME)" ]; then \
		echo "Error: SYSTEMC_HOME not set!"; \
		echo "Please set your SystemC environment variables"; \
		exit 1; \
	fi
	@if [ ! -d "$(FC4SC_HOME)" ]; then \
		echo "Error: FC4SC not found at $(FC4SC_HOME)"; \
		echo "Run: git submodule add https://github.com/amiq-consulting/fc4sc.git external/fc4sc"; \
		exit 1; \
	fi
	@echo "SystemC: $(SYSTEMC_HOME)"
	@echo "FC4SC: $(FC4SC_HOME)"

# Build target
$(TARGET): $(COUNTER_OBJS)
	$(CXX) $(COUNTER_OBJS) -o $(TARGET) $(LDFLAGS)

# Compile counter sources
src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $(INCLUDES) -c $< -o $@

# Compile FC4SC sources
$(FC4SC_SRC)/%.o: $(FC4SC_SRC)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Run simulation
run: $(TARGET)
	./$(TARGET)

# Generate coverage report (requires lcov)
coverage-report: run
	@if command -v lcov >/dev/null 2>&1; then \
		echo "Generating LCOV coverage report..."; \
		lcov --capture --directory . --output-file coverage.info; \
		lcov --remove coverage.info '/usr/*' '*/external/*' --output-file coverage_filtered.info; \
		genhtml coverage_filtered.info --output-directory coverage_html; \
		echo "Coverage report: coverage_html/index.html"; \
	else \
		echo "Error: lcov not found. Install with:"; \
		echo "  Ubuntu/Debian: sudo apt-get install lcov"; \
		echo "  RHEL/CentOS: sudo yum install lcov"; \
		echo "  Or use 'make coverage-simple' for basic coverage info"; \
		exit 1; \
	fi

# Simple coverage report using gcov (no lcov required)
coverage-simple: run
	@echo "Generating simple coverage report..."
	@for file in src/*.cpp; do \
		base=$$(basename $$file .cpp); \
		if [ -f "src/$$base.gcda" ]; then \
			echo "Coverage for $$file:"; \
			gcov -b -c src/$$base.cpp | grep -E "(File|Lines|Branches)"; \
			echo ""; \
		fi \
	done

# Clean
clean:
	rm -f $(COUNTER_OBJS) $(TARGET) *.info
	rm -f *.gcov src/*.gcda src/*.gcno
	rm -rf coverage_html
	rm -f *.vcd *.xml *.html

# Setup FC4SC submodule
setup-fc4sc:
	git submodule add https://github.com/amiq-consulting/fc4sc.git external/fc4sc
	git submodule update --init --recursive

.PHONY: all check_env run coverage-report clean setup-fc4sc