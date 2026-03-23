section .text

global load_gdt

load_gdt:
	mov		eax, [esp + 4]			;get the gdtr pointer in the argument list
	lgdt	[eax]

	mov		ax, 0x10
    mov		ds, ax
    mov		es, ax
    mov		fs, ax
    mov		gs, ax

    call	.get_eip
.reload_cs:
    ret								; returns correctly to gdt_init

.get_eip:							; maintain eip while reloading CS
    pop		eax
    push	dword 0x08
    push	eax
    retf
