#include <inc/kernel.h>

struct	s_vga vga;

extern uint32_t	kernel_code_end;

void	kernel_main(multiboot_info_t *multiboot) {
	(void)multiboot;
	init_window();

	int	a;
	int	b;
	printk("stack a : %p\n", &a);
	printk("stack b : %p\n", &b);
	printk("data vga : %p\n", &vga);
	printk("kernel code end : %p\n", &kernel_code_end);

	handle_keyboard();
}
