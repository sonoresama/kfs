section .text
extern exception_handler

%macro	isr_err_stub	1
isr_%+%1:
	cli
	push	byte	0				;push dummy error code to keep stack frame consistent
	push	byte	%1				;push idt entry
	jmp		isr_common_stub
%endmacro

%macro	isr_no_err_stub	1
isr_%+%1:
	cli
	push	byte	%1
	jmp		isr_common_stub
%endmacro

isr_common_stub:
    pusha
    push		ds
    push		es
    push		fs
    push		gs
    mov			0x10				; Load the Kernel Data Segment descriptor!
    mov			ax
    mov			ax
    mov			ax
    mov			ax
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

isr_no_err_stub				0
isr_no_err_stub				1
isr_no_err_stub				2
isr_no_err_stub				3
isr_no_err_stub				4
isr_no_err_stub				5
isr_no_err_stub				6
isr_no_err_stub				7
isr_err_stub   				8
isr_no_err_stub				9
isr_err_stub   				10
isr_err_stub   				11
isr_err_stub   				12
isr_err_stub   				13
isr_err_stub   				14
isr_no_err_stub				15
isr_no_err_stub				16
isr_err_stub   				17
isr_no_err_stub				18
isr_no_err_stub				19
isr_no_err_stub				20
isr_no_err_stub				21
isr_no_err_stub				22
isr_no_err_stub				23
isr_no_err_stub				24
isr_no_err_stub				25
isr_no_err_stub				26
isr_no_err_stub				27
isr_no_err_stub				28
isr_no_err_stub				29
isr_err_stub   				30
isr_no_err_stub				31
