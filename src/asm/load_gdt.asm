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

	jmp		0x08:.reload_cs			;far jump to load code segment
.reload_cs:
    ret								;returns correctly to gdt_init
