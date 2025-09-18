#include <systemc.h>
#include "counter.h"
#include "coverage_model.h"

SC_MODULE(CounterTestbench) {
    // Signals
    sc_signal<bool> clk;
    sc_signal<bool> reset;
    sc_signal<bool> enable;
    sc_signal<bool> up_down;
    sc_signal<sc_uint<4>> load_value;
    sc_signal<bool> load;
    sc_signal<sc_uint<8>> count;
    sc_signal<bool> overflow;
    sc_signal<bool> underflow;
    sc_signal<bool> max_count;
    
    // DUT and Coverage Model
    Counter* dut;
    CounterCoverageModel* coverage_model;
    
    SC_CTOR(CounterTestbench) {
        // Instantiate DUT
        dut = new Counter("dut");
        dut->clk(clk);
        dut->reset(reset);
        dut->enable(enable);
        dut->up_down(up_down);
        dut->load_value(load_value);
        dut->load(load);
        dut->count(count);
        dut->overflow(overflow);
        dut->underflow(underflow);
        dut->max_count(max_count);
        
        // Instantiate Coverage Model
        coverage_model = new CounterCoverageModel("coverage_model");
        coverage_model->clk(clk);
        coverage_model->reset(reset);
        coverage_model->enable(enable);
        coverage_model->up_down(up_down);
        coverage_model->load_value(load_value);
        coverage_model->load(load);
        coverage_model->count(count);
        coverage_model->overflow(overflow);
        coverage_model->underflow(underflow);
        coverage_model->max_count(max_count);
        
        // Test processes
        SC_THREAD(clock_gen);
        SC_THREAD(comprehensive_test);
    }
    
    void clock_gen();
    void comprehensive_test();
    
    ~CounterTestbench() {
        delete dut;
        delete coverage_model;
    }
};

void CounterTestbench::clock_gen() {
    clk.write(false);
    while (true) {
        wait(5, SC_NS);
        clk.write(!clk.read());
    }
}

void CounterTestbench::comprehensive_test() {
    // Initialize
    reset.write(true);
    enable.write(false);
    up_down.write(true);
    load.write(false);
    load_value.write(0);
    
    wait(20, SC_NS);
    
    std::cout << "Starting FC4SC Coverage Test..." << std::endl;
    
    // Test 1: Reset and basic functionality
    std::cout << "\nTest 1: Reset and Basic Functionality" << std::endl;
    reset.write(false);
    wait(10, SC_NS);
    
    // Test 2: Count up through all ranges
    std::cout << "Test 2: Count Up - All Value Ranges" << std::endl;
    enable.write(true);
    up_down.write(true);
    for (int i = 0; i < 270; i++) {
        wait(10, SC_NS);
        if (i % 50 == 0) {
            std::cout << "Count: " << count.read() << std::endl;
        }
    }
    
    // Test 3: Count down
    std::cout << "Test 3: Count Down" << std::endl;
    up_down.write(false);
    for (int i = 0; i < 100; i++) {
        wait(10, SC_NS);
    }
    
    // Test 4: Load operations with different values
    std::cout << "Test 4: Load Operations" << std::endl;
    enable.write(false);
    for (int val = 0; val < 16; val++) {
        load_value.write(val);
        load.write(true);
        wait(10, SC_NS);
        load.write(false);
        wait(10, SC_NS);
        std::cout << "Loaded value " << val << ", count: " << count.read() << std::endl;
    }
    
    // Test 5: Enable/disable patterns
    std::cout << "Test 5: Enable/Disable Patterns" << std::endl;
    load_value.write(100);
    load.write(true);
    wait(10, SC_NS);
    load.write(false);
    
    for (int i = 0; i < 20; i++) {
        enable.write(i % 3 != 0);  // Various enable patterns
        up_down.write(i % 2);      // Alternate directions
        wait(10, SC_NS);
    }
    
    // Test 6: Edge case hunting
    std::cout << "Test 6: Edge Cases" << std::endl;
    
    // Force overflow
    load_value.write(15);  // Load max load value (255 equivalent)
    load.write(true);
    wait(10, SC_NS);
    load.write(false);
    
    enable.write(true);
    up_down.write(true);
    for (int i = 0; i < 10; i++) {
        wait(10, SC_NS);
        if (overflow.read()) {
            std::cout << "Overflow detected!" << std::endl;
        }
    }
    
    // Force underflow
    reset.write(true);
    wait(10, SC_NS);
    reset.write(false);
    enable.write(true);
    up_down.write(false);
    wait(10, SC_NS);
    if (underflow.read()) {
        std::cout << "Underflow detected!" << std::endl;
    }
    
    // Test 7: Random stimulus for corner cases
    std::cout << "Test 7: Random Stimulus" << std::endl;
    srand(time(nullptr));
    for (int i = 0; i < 200; i++) {
        enable.write(rand() % 2);
        up_down.write(rand() % 2);
        if (rand() % 10 == 0) {  // Occasional load
            load_value.write(rand() % 16);
            load.write(true);
            wait(10, SC_NS);
            load.write(false);
        }
        wait(10, SC_NS);
    }
    
    // End test
    std::cout << "\nAll tests completed!" << std::endl;
    wait(50, SC_NS);
    
    // Print final coverage report
    coverage_model->print_coverage_report();
    
    std::cout << "\nSimulation completed successfully!" << std::endl;
    
    sc_stop();
}

int sc_main(int argc, char* argv[]) {
    // Initialize FC4SC context
    
    CounterTestbench tb("testbench");
    
    std::cout << "Starting SystemC simulation with FC4SC coverage..." << std::endl;
    sc_start();
    
    return 0;
}