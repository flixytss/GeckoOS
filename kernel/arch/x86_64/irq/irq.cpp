#include <arch/x86_64/irq.h>
#include <drivers/acpi/acpi-driver.h>
#include <drivers/apic/ioapic.h>
#include <drivers/clock/lapic.h>
#include <arch/x86_64/idt.h>
#include <arch/x86_64/isr.h>
#include <gk/io.h>
#include <sys/types.h>
#include <terminal/printf.h>
#include <terminal/terminal.h>

extern void irq_common_stub();
#define MAX_IRQS 223

/* I think the IRQ is causing a general protection fault at boot, but it only happens sometimes */

struct irqinterruption {
    irqinterrupt_t interruption;
    void* arg;
};

extern void (*irq_stub_table[MAX_IRQS])(void);
struct irqinterruption irq_routines_table[MAX_IRQS][3];

extern bool has_apic;

int irq_install_handler(int irq, irqinterrupt_t handler, void* arg, int flags) {
    if (has_apic) {
        for (int i = 0; i < 10; i++) {
            const struct madt_iso* iso = global_acpi->isos[i];
            if (iso->irq == irq) {
                irq = iso->gsi;
                flags = iso->flags;
            }
        }

        ioapic_redirect_irq(irq, irq + 32, flags);
    }

    int free = 0;
    while (irq_routines_table[irq][free++].interruption);
    free--;
    irq_routines_table[irq][free].interruption = handler;
    irq_routines_table[irq][free].arg = arg;

    return free;
}

void irq_uninstall_handler(int irq, int index) { irq_routines_table[irq][index].interruption = 0; }

void (*irq_handler)(registers_t*);
void apic_irq_handler(registers_t *regs) {
    int irq = regs->int_no - 32;
    for (int i = 0; i < 3; i++) {
        if (irq_routines_table[irq][i].interruption) {
            ((irqinterrupt_t)(irq_routines_table[irq][i].interruption))(regs, irq_routines_table[irq][i].arg);
        }
    }
    lapic_write(0xB0, 0);
}
void nonapic_irq_handler(registers_t *regs) {
    if (regs->int_no >= 40)
        outb(0xA0, 0x20);
    outb(0x20, 0x20);

    int irq = regs->int_no - 32;
    for (int i = 0; i < 3; i++)
        if (irq_routines_table[irq][i].interruption)
            ((irqinterrupt_t)(irq_routines_table[irq][i].interruption))(regs, irq_routines_table[irq][i].arg);
}

void irq_install() {
    for (int i = 32; i < 254; i++)
        idt_set_gate(i, (u64)irq_stub_table[i-32], 0x08, 0x8E);
    if (has_apic)
        irq_handler = apic_irq_handler;
    else
        irq_handler = nonapic_irq_handler;
}