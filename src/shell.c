#include <inc/kernel.h>

void	execute_command(void)
{
	uint16_t	eof = get_end_of_line();
	uint16_t	sof = vga.window->start_line;
	uint16_t	size = eof - sof;
	char		readline[size + 1];
	uint16_t	*command = vga.v_buffer + sof;
	
	to_string(readline, command, size);
	readline[size] = 0;

	printk("\n");
	if (strncmp(readline, "halt", 5) == 0) {
		printk("\nHalting the processor...\n");
		asm volatile ("hlt");
	} else if (strncmp(readline, "reboot", 7) == 0) {
		reboot();
	} else {
		printk("Command not found\n");
	}
	printk("%s", PROMPT);
	vga.window->start_line = get_v_buffer_pos();
}
