section .text
extern	exception_handler
extern	irq_handler

;MACROS

	;Define isr function with 
%macro	isr_err		1
global isr_%+%1
isr_%+%1:
	cli
	push	byte	%1				;push idt entry
	jmp		isr_err_common
%endmacro

%macro	isr_no_err	1
global isr_%+%1
isr_%+%1:
	cli
	push	byte	0				;push dummy error code to keep stack frame consistent
	push	byte	%1
	jmp		isr_err_common
%endmacro

%macro	isr_irq		1
global isr_%+%1
isr_%+%1:
	cli
	push	byte	0
	push	byte	%1
	jmp		isr_irq_common
%endmacro

isr_err_common:
    pusha
    push		ds
    push		es
    push		fs
    push		gs
    mov			ax,	0x10				; Load the Kernel Data Segment descriptor!
    mov	ds,		ax
	mov es,		ax
	mov	fs,		ax
	mov	gs,		ax
	;Should also move stack segment -> don't care because on va paginer
    mov	eax,	esp					; Push us the stack
    push		eax
    mov	eax,	exception_handler
    call		eax					; A special call, preserves the 'eip' register
    pop			eax
    pop			gs
    pop			fs
    pop			es
    pop			ds
    popa
    add	esp,	8					; Cleans up the pushed error code and pushed ISR number
    iret							; pops 5 things at once: CS, EIP, EFLAGS, SS, and ESP!

isr_irq_common:
    pusha
    push		ds
    push		es
    push		fs
    push		gs
    mov			ax,	0x10				; Load the Kernel Data Segment descriptor!
    mov	ds,		ax
	mov es,		ax
	mov	fs,		ax
	mov	gs,		ax
	;Should also move stack segment -> don't care because on va paginer
    mov	eax,	esp					; Push us the stack
    push		eax
    mov	eax,	irq_handler
    call		eax					; A special call, preserves the 'eip' register
    pop			eax
    pop			gs
    pop			fs
    pop			es
    pop			ds
    popa
    add	esp,	8					; Cleans up the pushed error code and pushed ISR number
    iret							; pops 5 things at once: CS, EIP, EFLAGS, SS, and ESP!

	;ISR functions
isr_no_err				0
isr_no_err				1
isr_no_err				2
isr_no_err				3
isr_no_err				4
isr_no_err				5
isr_no_err				6
isr_no_err				7
isr_err   				8
isr_no_err				9
isr_err   				10
isr_err   				11
isr_err   				12
isr_err   				13
isr_err   				14
isr_no_err				15
isr_no_err				16
isr_err   				17
isr_no_err				18
isr_no_err				19
isr_no_err				20
isr_no_err				21
isr_no_err				22
isr_no_err				23
isr_no_err				24
isr_no_err				25
isr_no_err				26
isr_no_err				27
isr_no_err				28
isr_no_err				29
isr_err   				30
isr_no_err				31

	;IRQ functions
isr_irq					32			;IRQ0
isr_irq					33			;IRQ1 -> keyboard
