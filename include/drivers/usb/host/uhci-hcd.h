#pragma once

#include <drivers/pci.h>
#include <drivers/usb/hcd.h>
#include <sys/types.h>

#define USBCMD  0x00 // USB Command
#define USBSTS  0x02 // USB Status
#define USBINTR 0x04 // USB Interrupt enable
#define FRNUM   0x06 // Frame number
#define FRBASE  0x08 // Frame List Base Address
#define SOFMOD  0x0C // Start Of Frame Modify
#define PORTSC1 0x10 // Port 1 Status/Control

// Command register bits
#define CMD_MAXP    (1 << 7) // Max Packet Size
#define CMD_CF      (1 << 6) // Configure Flag
#define CMD_SWDBG   (1 << 5) // Software Debug
#define CMD_FGR     (1 << 4) // Force Global Resume
#define CMD_EGSM    (1 << 3) // Enter Global Suspend Mode
#define CMD_GRESET  (1 << 2) // Global Reset
#define CMD_HCRESET (1 << 1) // Host Controller Reset
#define CMD_RS      (1 << 0) // Run/Stop

// Status register bits
#define STS_HCHALT  (1 << 5)
#define STS_HCPR    (1 << 4) // Host Controller Process Error
#define STS_HSE     (1 << 3) // Host System Error
#define STS_RD      (1 << 2) // Resume Detecte
#define STS_UEI     (1 << 1) // USB Error Interrupt
#define STS_UI      (1 << 0) // USB Interrupt

// Interrupt enable registers bits
#define INTR_SPIE   (1 << 3) // Short Packet Interrupt Enable
#define INTR_IOCE   (1 << 2) // Interrupt on Complete (IOC) Enable
#define INTR_RIE    (1 << 1) // Resume Interrupt Enable
#define INTR_TIE    (1 << 0) // Timeout/CRC Interrupt Enable

// Port registers bits
#define PRT_SUSPEND (1 << 12) // Suspend (R/W)
#define PRT_RESET   (1 << 9)  // Port reset (R/W)
#define PRT_LSDA    (1 << 8)  // Low Speed Device Attached (R/O)
#define PRT_RD      (1 << 6)  // Resume Detect (R/W)
#define PRT_LS      (1 << 4)  // Line status (R/O) (2 Bits)
#define PRT_PEDC    (1 << 3)  // Port Enable/Disable Change (R/WC)
#define PRT_PED     (1 << 2)  // Port Enabled/Disabled (R/W)
#define PRT_CSC     (1 << 1)  // Connect Status Change (R/WC)
#define PRT_CCS     (1 << 0)  // Current Connect Status (R/O)

enum uhci_rh_state {
    UHCI_RH_RUNNING = 1,
    UHCI_RH_SUSPENDED,
    UHCI_RH_STOP,
    UHCI_RH_RESUMING,
};

struct uhci_td {
    u32 next;
    u32 status;
    u32 packet_header;
    u32 buffer;

    // we have 128 bits free, but i dont know what to do with them
} __attribute__((packed));
struct uhci_qh {
    u32 horizontal_pointer;
    u32 vertical_pointer;
} __attribute__((packed));

struct uhci_hcd {
    struct pci_dev* dev;
    u16 io_port;
    u16 rh_numports;

    // frame list
    void* frame_list_dma; // this is just an aligned address by kmalloc
    u32 frame_number;

    struct uhci_td** td_pool;
    struct uhci_qh** qh_pool;

    unsigned int is_stopped     : 1;
    unsigned int is_initialized : 1;
    enum uhci_rh_state rh_state;
};

#define UHCI_NUMFRAMES      1024
#define UHCI_MAX_SOF_NUM    2047

u8 uhci_readb(const struct uhci_hcd *hcd, u16 offset);
u16 uhci_readw(const struct uhci_hcd *hcd, u16 offset);
u32 uhci_readl(const struct uhci_hcd *hcd, u16 offset);
void uhci_writeb(const struct uhci_hcd *hcd, u16 offset, u8 data);
void uhci_writew(const struct uhci_hcd *hcd, u16 offset, u16 data);
void uhci_writel(const struct uhci_hcd *hcd, u16 offset, u32 data);

int uhci_start(struct hcd* hcd);
struct hcd* uhci_create(struct pci_dev* dev);

int uhci_reset_port(struct uhci_hcd* uhci, u16 port);
