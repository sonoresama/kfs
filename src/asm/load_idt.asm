section .text

global load_idt

load_idt:
	mov		eax, [esp + 4]			;get the idtr pointer in the argument list
	lidt	[eax]
	ret
