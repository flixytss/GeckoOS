#ifndef _IRQ_H
#define _IRQ_H

#include <arch/x86_64/isr.h>

#define IRQ_HANDLED 0

typedef u32 irqstatus_t;
typedef irqstatus_t (*irqinterrupt_t)(registers_t* regs, void* arg);

int irq_install_handler(int irq, irqinterrupt_t handler, void* arg, int flags);
void irq_uninstall_handler(int irq, int index);
extern void irq_install();

#endif