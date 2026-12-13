#include <boot/multiboot.h>
#include <sys/types.h>
#include <drivers/framebuffer.hpp>

FrameBuffer::FrameBuffer(const multiboot2_tag_framebuffer_t* tag) :
    fb_base_addr(tag->framebuffer_addr), fb_width(tag->framebuffer_width), fb_height(tag->framebuffer_height),
    fb_pitch(tag->framebuffer_pitch), fb_bpp(tag->framebuffer_pitch) {}

void FrameBuffer::draw_pixel(u32 x, u32 y, u32 color) {
    if (x >= this->fb_width || y >= this->fb_height)
        return;
    ((volatile u32*)(fb_base_addr + (u64)y * fb_pitch))[x] = color;
}
