#include <drivers/clock/hpet.h>
#include <terminal/printf.h>
#include <mem/paging.h>
#include <mem/mmu.h>

#define FSEC_PER_SEC  1000000000000000LL

#define CAPABILITIES  0x000
#define CONFIGURATION 0x010
#define INTERRUPT     0x020
#define MAIN_COUNTER  0x0F0
// And then the timers

// CFG Bits
#define HPET_CFG_ENABLE 0x001
#define HPET_CFG_LEGACY 0x002

// Timers Bits
#define Tn_INT_ROUTE_CNF 0x3E00
#define Tn_32MODE_CNF    0x0100
#define Tn_SIZE_CAP      0x0020
#define Tn_PER_INT_CAP   0x0010
#define Tn_TYPE_CNF      0x0008
#define Tn_VAL_SET_CNF   0x0040
#define Tn_INT_TYPE_CNF  0x0002
#define Tn_FSB_EN_CNF    0x4000

// Getting the timers registers
#define HPET_Tn_CFG(n)		(0x100 + 0x20 * n)
#define HPET_Tn_CMP(n)		(0x108 + 0x20 * n)
#define HPET_Tn_ROUTE(n)	(0x110 + 0x20 * n)

#define HPET_GET_TIMERS(regs) (((regs)->capabilities & 0x1F00) >> 8)

struct hpet_timer_regs {
    volatile u64 config;

    union {
        volatile u64 v64;
        volatile u64 v32;
    } counter;

    volatile u64 fsb_route[2];
};

struct hpet_regs { // I saw this code in haiku's repository
    /* _n are reserved */
    volatile u64 capabilities;
    volatile u64 _1;
    volatile u64 config;
    volatile u64 _2;
    volatile u64 interruptions;

    volatile u64 _3[25];
    union {
        volatile u64 v64;
        volatile u64 v32;
    } counter;
    volatile u64 _4;
};

struct hpet_timer {
    struct hpet_timer_regs* regs;
    u32 irq;
};

struct hpet_base {
    struct hpet_regs* regs;
    struct hpet_timer timer;

    u64 frec;
    u32 timers_count;
};

static struct hpet_base hpet_base;

#ifdef DEBUG
    static void hpet_print_id() {
        u32 id = hpet_base.regs->capabilities;

        dprintf("vendor_id: 0x%x\n", (id & 0xFFFF0000) >> 16);
        dprintf("legacy_replacement_capability: %s\n", (id & (1 << 15)) ? "capable" : "not capable");
        dprintf("64bits: %s\n", (id & (1 << 13)) ? "capable" : "not capable");
        dprintf("timers: %d\n", ((id & 0x00001F00) >> 8));
        dprintf("revision: 0x%x\n", (id & 0xFF));
    }
#endif

static void hpet_timer_init(struct hpet_timer* timer) {
    /*
        Every comparator must be capable
        of non-periodic mode (one-shot mode)
    */
    timer->irq = 6;

    u64 cfg = timer->regs->config;

    // One shot
    cfg &= ~Tn_TYPE_CNF;

    // Level triggered
    cfg |= Tn_INT_TYPE_CNF;
    cfg &= ~Tn_FSB_EN_CNF;

#ifdef HPET64
    cfg &= ~Tn_32MODE_CNF;
#else
    cfg |= Tn_32MODE_CNF;
#endif

    cfg |= (timer->irq << 9) & Tn_INT_ROUTE_CNF;
    timer->irq = (cfg & Tn_INT_ROUTE_CNF) >> 9;

    timer->regs->config = cfg;
}

void hpet_init(struct hpet* hpet) {
    u32 period;

    vmm_map(vmm_get_pml4(), hpet->address.address, hpet->address.address, PTE_PRESENT | PTE_CACHE_DISABLE);
    hpet_base.regs = (struct hpet_regs*)hpet->address.address;

    hpet_base.frec = FSEC_PER_SEC;
    period = hpet_base.regs->capabilities >> 32; // Read PERIOD
    hpet_base.frec /= period;

    #ifdef DEBUG
        hpet_print_id();
    #endif

    // Store the timers count
    hpet_base.timers_count = HPET_GET_TIMERS(hpet_base.regs) + 1;

    // Sanitize global configuration
    hpet_base.regs->config &= ~(HPET_CFG_ENABLE | HPET_CFG_LEGACY);

    // Enable
    hpet_base.regs->config |= HPET_CFG_ENABLE;

    hpet_base.timer.regs = (struct hpet_timer_regs*)(hpet->address.address + HPET_Tn_CFG(0));

    // Only enables one timer to one-shot
    hpet_timer_init(&hpet_base.timer);
}

void hpet_disable(struct hpet_base* base)
    { base->regs->config &= ~HPET_CFG_ENABLE; }