#include <boot/multiboot.h>
#include <sys/types.h>

class Multiboot2 {
    const multiboot2_info_header_t* mbi;

    const multiboot2_tag_t* tag;
public:
    Multiboot2(u64 addr) : mbi(reinterpret_cast<const multiboot2_info_header_t*>(addr)) {
        this->tag = reinterpret_cast<const multiboot2_tag_t*>(mbi + 1);
    }

    template<typename F>
    void for_each(F f) {
        for (;;) {
            if (tag->type == MULTIBOOT2_TAG_TYPE_END) break;
            f(tag);

            tag = MULTIBOOT2_TAG_NEXT(tag);
        }
    }

    static bool is_magic_valid(u64 magic)
        { return magic == MULTIBOOT2_BOOTLOADER_MAGIC; }
};

typedef struct MultibootInfo {
    struct {
        u64 g_fb_addr;
        u32 g_fb_width;
        u32 g_fb_height;
        u32 g_fb_pitch;
        u8  g_fb_bpp;
    } Framebuffer;
    const multiboot2_tag_acpi_t* acpi;
    const multiboot2_tag_mmap_t* mmap;
} MultibootInfo_t;

extern void _entry(u64);
extern "C" void multiboot2_main(u64 magic, u64 mbi_addr)
{
    MultibootInfo_t info;
    Multiboot2 multiboot(mbi_addr);
    if (!Multiboot2::is_magic_valid(magic))
        for (;;); asm volatile("hlt");

    multiboot.for_each([&info](const multiboot2_tag_t* tag){
        const multiboot2_tag_framebuffer_t* fb;

        switch (tag->type) {
            case MULTIBOOT2_TAG_TYPE_FRAMEBUFFER:
                fb = reinterpret_cast<const multiboot2_tag_framebuffer*>(tag);

                info.Framebuffer.g_fb_addr   = fb->framebuffer_addr;
                info.Framebuffer.g_fb_width  = fb->framebuffer_width;
                info.Framebuffer.g_fb_height = fb->framebuffer_height;
                info.Framebuffer.g_fb_pitch  = fb->framebuffer_pitch;
                info.Framebuffer.g_fb_bpp    = fb->framebuffer_bpp;

                // fb_init(Multiboot2.Framebuffer.g_fb_addr, Multiboot2.Framebuffer.g_fb_width, Multiboot2.Framebuffer.g_fb_height, Multiboot2.Framebuffer.g_fb_pitch, Multiboot2.Framebuffer.g_fb_bpp);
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
