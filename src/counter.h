#ifndef COUNTER_H
#define COUNTER_H

#include <systemc.h>

SC_MODULE(Counter) {
    // Ports
    sc_in<bool> clk;
    sc_in<bool> reset;
    sc_in<bool> enable;
    sc_in<bool> up_down;
    sc_in<sc_uint<4>> load_value;  // New: load value
    sc_in<bool> load;              // New: load enable
    sc_out<sc_uint<8>> count;
    sc_out<bool> overflow;
    sc_out<bool> underflow;
    sc_out<bool> max_count;        // New: max count indicator
    
    // Internal state
    sc_uint<8> counter_reg;
    bool prev_enable, prev_up_down;
    
    SC_CTOR(Counter) : counter_reg(0), prev_enable(false), prev_up_down(true) {
        SC_METHOD(counter_process);
        sensitive << clk.pos();
        
        SC_METHOD(output_process);
        sensitive << clk.pos();
    }
    
    void counter_process();
    void output_process();
};

#endif