#include <boot/multiboot2.hpp>
#include <sys/types.h>

struct Multiboot2 Multiboot2;

extern void _entry(u64);
void multiboot2_main(u64 magic, u64 mbi_addr)
{
    Multiboot2.g_mbi_addr = mbi_addr;

    if (magic == MULTIBOOT2_BOOTLOADER_MAGIC)
        for (;;)
            asm volatile("halt");

    multiboot2_info_header_t *mbi = (multiboot2_info_header_t *)(uintptr_t)mbi_addr;
    multiboot2_tag_t *tag = (multiboot2_tag_t *)((uintptr_t)mbi + sizeof(multiboot2_info_header_t));

    struct multiboot2_tag_framebuffer *fb = static_cast<struct multiboot2_tag_framebuffer*>(nullptr);
    struct multiboot2_tag_mmap *mmap_tag = static_cast<struct multiboot2_tag_mmap*>(nullptr);
    struct multiboot2_mmap_entry *entry = static_cast<struct multiboot2_mmap_entry*>(nullptr);

    for (;;) {
        switch (tag->type) {
            case MULTIBOOT2_TAG_TYPE_FRAMEBUFFER:
                fb = (struct multiboot2_tag_framebuffer *)tag;
                Multiboot2.Framebuffer.g_fb_addr   = fb->framebuffer_addr;
                Multiboot2.Framebuffer.g_fb_width  = fb->framebuffer_width;
                Multiboot2.Framebuffer.g_fb_height = fb->framebuffer_height;
                Multiboot2.Framebuffer.g_fb_pitch  = fb->framebuffer_pitch;
                Multiboot2.Framebuffer.g_fb_bpp    = fb->framebuffer_bpp;

                fb_init(Multiboot2.Framebuffer.g_fb_addr, Multiboot2.Framebuffer.g_fb_width, Multiboot2.Framebuffer.g_fb_height, Multiboot2.Framebuffer.g_fb_pitch, Multiboot2.Framebuffer.g_fb_bpp);
                break;
            case MULTIBOOT2_TAG_TYPE_ACPI_NEW:
            case MULTIBOOT2_TAG_TYPE_ACPI_OLD:
                acpi_info_grub = ((struct multiboot2_tag_acpi*)tag);
                break;
            #ifdef DEBUG
                case MULTIBOOT2_TAG_TYPE_BOOT_LOADER_NAME:
                    bootloader_info = ((struct multiboot2_tag_bootloader_name*)tag);
                    break;
            #endif
            case MULTIBOOT2_TAG_TYPE_MMAP:
                mmap_tag = (struct multiboot2_tag_mmap *)tag;
                entry  = mmap_tag->entries;

                while ((uintptr_t)entry < (uintptr_t)tag + tag->size) {
                    if (entry->type == MULTIBOOT2_MEMORY_AVAILABLE) {                            
                        if (entry->length > heap.length) {
                            heap = *entry;
                            max_addr_used = entry->base_addr + entry->length;
                        }
                    }
                    entry = (multiboot2_mmap_entry_t *)((uintptr_t)entry +
                                                        mmap_tag->entry_size);
                } break;
            case MULTIBOOT2_TAG_TYPE_END: goto exit;
        }
        tag = MULTIBOOT2_TAG_NEXT(tag);
    }
exit:
    _entry(mbi_addr);
}