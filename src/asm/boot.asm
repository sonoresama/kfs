; Declare constants for the multiboot header.
MBALIGN  	equ  1 << 0            					; align loaded modules on page boundaries
MEMINFO  	equ  1 << 1            					; provide memory map
;FRAMEBUFFER	equ	 1 << 2			   					; ask for framebuffer table from bootloader
MBFLAGS  	equ  MBALIGN | MEMINFO					; this is the Multiboot 'flag' field
MAGIC    	equ  0x1BADB002        					; 'magic number' lets bootloader find the header
CHECKSUM 	equ -(MAGIC + MBFLAGS) 					; checksum of above, to prove we are multiboot
                                					; CHECKSUM + MAGIC + MBFLAGS should be Zero (0)
section .multiboot
	align 4
		dd MAGIC
		dd MBFLAGS
		dd CHECKSUM

section .bss
	align 16
		stack_bottom:		resb	16384 ; 16 KiB is reserved for stack
		stack_top:
		_multiboot_info:	resd	1


section .text
global _start:function (_start.end - _start)
global reboot

extern	kernel_main					;void		kernel_main(uint32_t magic, unsigned int *multiboot)
extern	init_gdt					;void		init_gdt()
extern	init_idt					;uint32_t	init_gdt(multiboot_info_t *multiboot)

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
	; avoid interrupt catch of the tripple fault
	cli
	JMP 0xFFFF:0					;far jump to trigger triple fault
