#include <inc/kernel.h>

void	execute_command(void)
{
	uint16_t	eof = get_end_of_line();
	uint16_t	sof = get_start_of_line();
	uint16_t	size = eof - sof;
	char		readline[size + 1];
	uint16_t	*command = vga.v_buffer + sof;
	
	to_string(readline, command, size);
	readline[size] = 0;

	if (strncmp(readline, "halt", 5) == 0) {
		printk("\nHalting the processor...\n");
		asm volatile ("hlt");
	} else if (strncmp(readline, "reboot", 7) == 0) {
		reboot();
	} else {
		printk("\nCommand not found\n");
	}
}
