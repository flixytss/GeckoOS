#include <drivers/framebuffer.hpp>
#include <boot/class.hpp>
#include <sys/types.h>

MultibootInfo_t info;

extern void _entry(u64);
extern "C" void multiboot2_main(u64 magic, u64 mbi_addr)
{
    Multiboot2 multiboot(mbi_addr);
    if (!Multiboot2::is_magic_valid(magic))
        for (;;); asm volatile("hlt");

    multiboot.for_each([](const multiboot2_tag_t* tag){
        const multiboot2_tag_framebuffer_t* fb;

        switch (tag->type) {
            case MULTIBOOT2_TAG_TYPE_FRAMEBUFFER:
                info.framebuffer = FrameBuffer(reinterpret_cast<const multiboot2_tag_framebuffer*>(tag));
                break;
            case MULTIBOOT2_TAG_TYPE_ACPI_NEW:
            case MULTIBOOT2_TAG_TYPE_ACPI_OLD:
                info.acpi = reinterpret_cast<const multiboot2_tag_acpi_t*>(tag);
                break;
            case MULTIBOOT2_TAG_TYPE_MMAP:
                info.mmap = reinterpret_cast<const multiboot2_tag_mmap_t*>(tag);
                break;
        }
    });

    _entry(mbi_addr);
}
