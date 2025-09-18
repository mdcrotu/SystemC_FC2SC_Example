#include "coverage_model.h"

void CounterCoverageModel::sample_coverage() {
    // Only sample when not in reset
    if (!reset.read()) {
        // Sample basic operations
        if (enable.read()) {
            stats.enable_true_count++;
        } else {
            stats.enable_false_count++;
        }
        
        // Sample direction
        if (up_down.read()) {
            stats.up_direction_count++;
        } else {
            stats.down_direction_count++;
        }
        
        // Sample edge cases
        if (overflow.read()) {
            stats.overflow_count++;
        }
        if (underflow.read()) {
            stats.underflow_count++;
        }
        
        // Sample load operations
        if (load.read()) {
            stats.load_count++;
            stats.load_value_bins[load_value.read().to_int()]++;
        }
        
        // Sample count values in bins
        int count_val = count.read().to_int();
        stats.value_bins[count_val]++;
    }
}

void CounterCoverageModel::print_coverage_report() {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "BASIC COVERAGE REPORT" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    // Print basic operation counts
    std::cout << "Enable Coverage:" << std::endl;
    std::cout << "  Enable True:  " << stats.enable_true_count << " times" << std::endl;
    std::cout << "  Enable False: " << stats.enable_false_count << " times" << std::endl;
    
    std::cout << "\nDirection Coverage:" << std::endl;
    std::cout << "  Up Count:   " << stats.up_direction_count << " times" << std::endl;
    std::cout << "  Down Count: " << stats.down_direction_count << " times" << std::endl;
    
    std::cout << "\nEdge Cases:" << std::endl;
    std::cout << "  Overflow events:  " << stats.overflow_count << " times" << std::endl;
    std::cout << "  Underflow events: " << stats.underflow_count << " times" << std::endl;
    
    std::cout << "\nLoad Operations: " << stats.load_count << " times" << std::endl;
    
    // Print value distribution
    std::cout << "\nCount Value Distribution:" << std::endl;
    for (const auto& bin : stats.value_bins) {
        std::cout << "  Value " << bin.first << ": " << bin.second << " times" << std::endl;
    }
    
    if (!stats.load_value_bins.empty()) {
        std::cout << "\nLoad Value Distribution:" << std::endl;
        for (const auto& bin : stats.load_value_bins) {
            std::cout << "  Load Value " << bin.first << ": " << bin.second << " times" << std::endl;
        }
    }
    
    std::cout << std::string(60, '=') << std::endl;
}