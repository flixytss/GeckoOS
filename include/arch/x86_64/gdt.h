#pragma once

#include <sys/types.h>

/*
 * Code from https://github.com/Exclavia/Kernel-Dev/blob/main/chapters/04-gdt-and-idt.md#42-the-global-descriptor-table-practical
 */
struct gdt_segment_descriptor
{
   u16 limit_low;           // The lower 16 bits of the limit.
   u16 base_low;            // The lower 16 bits of the base.
   u8  base_middle;         // The next 8 bits of the base.
   u8  access;              // Access flags, determine what ring this segment can be used in.
   u8  granularity;         // Limit and flags
   u8  base_high;           // The last 8 bits of the base.
} __attribute__((packed));

struct gdt_long_segment_descriptor { // for the TSS
    u16 limit_low;
    u16 base_low;
    u8  base_middle;
    u8  access;
    u8  granularity;
    u8  base_high;
    u32 base;
    u32 reserved;
} __attribute__((packed));

struct gdtr {
    u16 size;
    u64 offset;
}  __attribute__((packed));

extern void load_gdt(struct gdtr*);
void init_gdt();

struct gdt_long_segment_descriptor create_long_descriptor(u64 base, u32 limit, u8 access, u8 flag);
void gdt_set_segment(u32 num, struct gdt_segment_descriptor segment);
void gdt_set_long_segment(u32 num, struct gdt_long_segment_descriptor segment);
