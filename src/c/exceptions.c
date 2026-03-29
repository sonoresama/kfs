#include <inc/kernel.h>

void exception_handler(regs_t	*esp) {
	switch (esp->int_no) {
		case 0:
			printk("Division by zero\n Int : %x		Err : %x\n", esp->int_no, esp->err_code);
			break;
		default:
			printk("CPU interrupt\n Int : %x		Err : %x\n", esp->int_no, esp->err_code);
			break;
	}
	__asm__ volatile ("cli; hlt");
}

