global idt_load

idt_load:
    mov eax, [esp + 4]  ; Get the pointer argument (idtr_ptr)
    lidt [eax]          ; Load the Interrupt Descriptor Table
    ret