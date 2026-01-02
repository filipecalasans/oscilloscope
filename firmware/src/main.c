
#include "multitask.h"

#include <stdint.h>

bool count_10() {
    static uint32_t counter = 0;
    counter += 1;
    return true;
}

bool count_100() {
    static uint32_t counter = 0;
    counter += 1;
    return true;
}

int main() {
    
    init_multitask();

    add_task(0, count_10, 10);
    add_task(1, count_100, 100);
    
    while(1) {

        run_scheduler();
    }
    return 0;
}
