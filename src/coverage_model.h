#ifndef COVERAGE_MODEL_H
#define COVERAGE_MODEL_H

#include <systemc.h>
#include "counter.h"
#include <map>
#include <iostream>

class CounterCoverageModel : public sc_module {
public:
    // Coverage target signals (connected to DUT)
    sc_in<bool> clk;
    sc_in<bool> reset;
    sc_in<bool> enable;
    sc_in<bool> up_down;
    sc_in<sc_uint<4>> load_value;
    sc_in<bool> load;
    sc_in<sc_uint<8>> count;
    sc_in<bool> overflow;
    sc_in<bool> underflow;
    sc_in<bool> max_count;
    
    // Coverage counters
    struct CoverageStats {
        int enable_true_count = 0;
        int enable_false_count = 0;
        int up_direction_count = 0;
        int down_direction_count = 0;
        int overflow_count = 0;
        int underflow_count = 0;
        int load_count = 0;
        std::map<int, int> value_bins;
        std::map<int, int> load_value_bins;
    } stats;
    
    // Constructor
    SC_CTOR(CounterCoverageModel) {
        SC_METHOD(sample_coverage);
        sensitive << clk.pos();
    }
    
    void sample_coverage();
    void print_coverage_report();
};

#endif