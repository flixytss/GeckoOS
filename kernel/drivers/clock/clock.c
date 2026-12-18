#include <drivers/clock/clock.h>

struct clock* leader_clock;

void set_root_clock(struct clock* clock)
    { leader_clock = clock; }
u64 clock_get_count()
    { return leader_clock->get_count(); }
void sleep(u64 ms)
    { leader_clock->sleep(ms); }
void clock_disable()
    { leader_clock->disable(); }
void clock_enable()
    { leader_clock->enable(); }
u64 clock_get_freq()
    { return leader_clock->freq; }
const char* clock_get_name()
    { return leader_clock->name; }