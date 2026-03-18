#include <inc/kernel.h>

struct	s_vga vga;

void	kernel_main(uint32_t magic, unsigned int *multiboot) {
	(void) magic; (void) multiboot;
	init_window();
	handle_keyboard();
}
