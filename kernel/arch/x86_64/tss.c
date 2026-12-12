#include <sys/types.h>
#include <arch/x86_64/gdt.h>
#include <arch/x86_64/tss.h>

struct tss system_tss[4];

#define KERNEL_STACK_SIZE 16384
#define USER_STACK_SIZE 16384

u8 kernel_stack[KERNEL_STACK_SIZE]
    __attribute__((aligned(16)));
u8 user_stack[USER_STACK_SIZE]
    __attribute__((aligned(4096)));

void init_tss() {
    struct gdt_long_segment_descriptor tss_segment = create_long_descriptor((u64)system_tss, sizeof(system_tss[0]) - 1, 0x89, 0x40);
    gdt_set_long_segment(5, tss_segment); // Segments[5 - 6] occupied by this TSS

    system_tss->rsp0 = (u64)kernel_stack + KERNEL_STACK_SIZE;

    load_tss();
}

void set_kernel_stack(int index, u64 stack)
    { system_tss[index].rsp0 = stack; }
