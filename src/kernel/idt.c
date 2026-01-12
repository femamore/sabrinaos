/*
 * SabrinaOS - A Hobby Kernel
 * Copyright (C) 2026 fembrina
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include "idt.h"

extern void idt_load(uint32_t);

idt_entry_t     idt[256];
idtr_t          idtr_ptr;

void idt_set_gate(uint8_t num, void* isr, uint8_t flags) {
    uint32_t addr       = (uint32_t)isr;
    idt[num].isr_low    = addr & 0xFFFF;
    idt[num].isr_high   = (addr >> 16) & 0xFFFF;
    idt[num].kernel_cs  = 0x08; // Offset 0x08 = Kernel Code Segment
    idt[num].reserved   = 0;
    idt[num].attributes = flags;
}

void init_idt(void) {
    // Zero the table so uninitialized interrupts don't jump to garbage
    for (int i = 0; i < 256; i++) {
        idt_set_gate(i, 0, 0); 
    }   

    // Fill the IDTR (Pointer)
    idtr_ptr.limit = (sizeof(idt_entry_t) * 256) - 1;
    idtr_ptr.base  = (uint32_t)&idt;

    idt_load((uint32_t)&idtr_ptr);
}