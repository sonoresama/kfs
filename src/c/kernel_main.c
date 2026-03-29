#include <inc/kernel.h>

struct	s_vga vga;

extern uint32_t	kernel_code_end;

void	kernel_main(multiboot_info_t *multiboot) {
	(void)multiboot;

	init_window();
	init_idt();
	__asm__ volatile("sti");
	while (true){}
}
