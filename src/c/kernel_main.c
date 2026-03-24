#include <inc/kernel.h>

struct	s_vga vga;

extern uint32_t	kernel_code_end;

void	kernel_main(multiboot_info_t *multiboot) {
	(void)multiboot;

	init_idt();
	init_window();
	handle_keyboard();
}
