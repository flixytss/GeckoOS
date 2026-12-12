#include <arch/x86_64/gdt.h>
#include <string.h>
#include <sys/types.h>

static struct gdt_segment_descriptor segments[7];
static struct gdtr gdtr;

/*
 * Code from http://wiki.osdev.org/GDT_Tutorial
 */
static struct gdt_segment_descriptor create_descriptor(u32 base, u32 limit, u8 access, u8 flag) {
    u64 descriptor = 0;

    descriptor =   limit       & 0x000F0000;         // set limit bits 19:16
    descriptor |= (access << 8)& 0x00F0FF00;         // this sets the access byte
    descriptor |= (flag << 20) & 0x00F00000;         // this sets the flags
    descriptor |= (base >> 16) & 0x000000FF;         // set base bits 23:16
    descriptor |=  base        & 0xFF000000;         // set base bits 31:24
    descriptor <<= 32;
    descriptor |= base  << 16;                       // set base bits 15:0
    descriptor |= limit  & 0x0000FFFF;               // set limit bits 15:0

    return *(struct gdt_segment_descriptor*)&descriptor;
}

struct gdt_long_segment_descriptor create_long_descriptor(u64 base, u32 limit, u8 access, u8 flag) {
    u64 d[2] = {0};

    d[0]  =  (u64)(limit & 0xFFFF);                  // limit 15:0
    d[0] |= (base & 0xFFFFFF) << 16;                 // base 23:0
    d[0] |= (u64)access << 40;                       // access byte
    d[0] |= (u64)((limit >> 16) & 0xF) << 48;        // limit 19:16
    d[0] |= (u64)(flag & 0xF) << 52;                 // flags
    d[0] |= ((base >> 24) & 0xFF) << 56;             // base 31:24
    d[1]  =  base >> 32;                             // base 63:32

    struct gdt_long_segment_descriptor out;
    memcpy(&out, d, sizeof(out));
    return out;
}
void gdt_set_segment(u32 num, struct gdt_segment_descriptor segment)
    { segments[num] = segment; }
void gdt_set_long_segment(u32 num, struct gdt_long_segment_descriptor segment)
    { (*(struct gdt_long_segment_descriptor*)&segments[num]) = segment; }

void init_gdt() {
    gdtr.size = sizeof(segments) - 1;
    gdtr.offset = (u64)segments;

    memset(segments, 0, sizeof(segments));
#define set_descriptor(num, base, limit, access, flag) gdt_set_segment(num, create_descriptor(base, limit, access, flag))
    set_descriptor(1, 0, 0xFFFFF, 0x9A, 0xA); // Kernel Mode Code Segment
    set_descriptor(2, 0, 0xFFFFF, 0x92, 0xC); // Kernel Mode Data Segment
    set_descriptor(3, 0, 0xFFFFF, 0xF2, 0xC); // User Mode Data Segment
    set_descriptor(4, 0, 0xFFFFF, 0xFA, 0xA); // User Mode Code Segment
    // TSS segment will be implemented in another function

    load_gdt(&gdtr);
}
