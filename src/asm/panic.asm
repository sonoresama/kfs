section .text

global panic
extern printk
extern print_n_stack

panic:
	; save all registers to the stack
	pushad
	mov eax, dword panic_str
	push eax
	; call prinkt with stack arguments (obviously)
	call printk
	pop eax
	popad
	mov eax, 5
	push eax
	call print_n_stack
	pop eax
	ret

section .rdata:
	panic_str: db "Registers:", 0xA, "EDI: %x, ESI: %x, EBP: %x, ESP: %x", 0xA, "EBX: %x, EDX: %x, ECX: %x, EAX: %x", 0xA, "Stack:", 0xA, 0