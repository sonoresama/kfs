; Declare constants for the multiboot header.
MBALIGN  	equ  1 << 0            					; align loaded modules on page boundaries
MEMINFO  	equ  1 << 1            					; provide memory map
;FRAMEBUFFER	equ	 1 << 2			   					; ask for framebuffer table from bootloader
MBFLAGS  	equ  MBALIGN | MEMINFO; | FRAMEBUFFER	; this is the Multiboot 'flag' field
MAGIC    	equ  0x1BADB002        					; 'magic number' lets bootloader find the header
CHECKSUM 	equ -(MAGIC + MBFLAGS) 					; checksum of above, to prove we are multiboot
                                					; CHECKSUM + MAGIC + MBFLAGS should be Zero (0)

; Declare a multiboot header that marks the program as a kernel. These are magic
; values that are documented in the multiboot standard. The bootloader will
; search for this signature in the first 8 KiB of the kernel file, aligned at a
; 32-bit boundary. The signature is in its own section so the header can be
; forced to be within the first 8 KiB of the kernel file.
section .multiboot
	align 4
		dd MAGIC
		dd MBFLAGS
		dd CHECKSUM

; The multiboot standard does not define the value of the stack pointer register
; (esp) and it is up to the kernel to provide a stack. This allocates room for a
; small stack by creating a symbol at the bottom of it, then allocating 16384
; bytes for it, and finally creating a symbol at the top. The stack grows
; downwards on x86. The stack is in its own section so it can be marked nobits,
; which means the kernel file is smaller because it does not contain an
; uninitialized stack. The stack on x86 must be 16-byte aligned according to the
; System V ABI standard and de-facto extensions. The compiler will assume the
; stack is properly aligned and failure to align the stack will result in
; undefined behavior.
section .bss
	align 16
		stack_bottom:		resb	16384 ; 16 KiB is reserved for stack
		stack_top:
		_multiboot_info:	resd	1


; The linker script specifies _start as the entry point to the kernel and the
; bootloader will jump to this position once the kernel has been loaded. It
; doesn't make sense to return from this function as the bootloader is gone.
; Declare _start as a function symbol with the given symbol size.
section .text
global _start:function (_start.end - _start)
global reboot

extern	kernel_main				;void	kernel_main(uint32_t magic, unsigned int *multiboot)
extern	init_gdt
extern	init_idt

_start:
	mov esp, stack_top

	mov		[_multiboot_info], ebx	;storing multiboot_structure
	push	ebx
	call	init_gdt				;return the new stack top in eax

	add		esp, 8					;clean stack

    mov		cx, 0x18				;setup new stack segment
    mov		ss, cx
    mov		esp, eax				;switch to new stack

	mov		ebx, [_multiboot_info]
	push	ebx
	call	kernel_main				;void	kernel_main(multiboot_info_t *multiboot)
	cli 	
									
.hang:
	hlt
	jmp .hang
.end:

reboot:
	JMP 0xFFFF:0					; far jump to trigger triple fault
