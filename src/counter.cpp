#include "counter.h"

void Counter::counter_process() {
    if (reset.read()) {
        counter_reg = 0;
        prev_enable = false;
        prev_up_down = true;
    } else if (load.read()) {
        // Load operation
        counter_reg = load_value.read();
    } else if (enable.read()) {
        prev_enable = enable.read();
        prev_up_down = up_down.read();
        
        if (up_down.read()) {
            // Count up
            if (counter_reg == 255) {
                counter_reg = 0;  // Wrap around
            } else {
                counter_reg++;
            }
        } else {
            // Count down
            if (counter_reg == 0) {
                counter_reg = 255;  // Wrap around
            } else {
                counter_reg--;
            }
        }
    }
}

void Counter::output_process() {
    count.write(counter_reg);
    overflow.write(counter_reg == 255 && enable.read() && up_down.read());
    underflow.write(counter_reg == 0 && enable.read() && !up_down.read());
    max_count.write(counter_reg == 255);
}