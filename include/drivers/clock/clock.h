#pragma once

#include <sys/types.h>

typedef u64 (*get_count_t)();
typedef void (*sleep_t)(u64 ms);
typedef void (*disable_t)();
typedef void (*enable_t)();

struct clock {
    const char* name;
    u64 freq;

    get_count_t get_count;
    sleep_t sleep;
    disable_t disable;
    enable_t enable;
};

void set_root_clock(struct clock* clock);
u64 clock_get_count();
void sleep(u64 ms);
void clock_disable();
void clock_enable();
u64 clock_get_freq();
const char* clock_get_name();