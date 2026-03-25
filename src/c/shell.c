#include <inc/kernel.h>
#include <inc/strings.h>

	/*Test function for CPU exception 1 : Division by Zero*/
void	div0() {
	int a = 2 / 0;
	printk("%i\n", a);
}

void	execute_command(void)
{
	uint16_t	eof = get_end_of_line();
	uint16_t	sof = vga.window->start_line;
	uint16_t	size = eof - sof;
	char		readline[size + 1];
	uint16_t	*buffer = vga.v_buffer + sof;
	
	to_string(readline, buffer, size);
	readline[size] = 0;

		/*Getting command and arguments*/
	char		*command = NULL;
	char		*args = NULL;
	bool		eoc = false;
	for (size_t i = 0; readline[i]; i++) {
		if (readline[i] == ' ') {
			if (command) {
				readline[i] = 0;
				eoc = true;
			}
			continue;
		}
		if (!command)
			command = readline + i;
		else if (eoc){
			args = readline + i;
			break;
		}
	}

	printk("\n");
	if (strncmp(command, "halt", 5) == 0) {
		printk("\nHalting the processor...\n");
		asm volatile ("hlt");
	} else if (strncmp(command, "reboot", 7) == 0) {
		reboot();
	} else if (strncmp(command, "div0", 4) == 0) {
		div0();
	} else if (strncmp(command, "stack", 5) == 0) {
		print_stack(args);
	} else {
		printk("Command not found\n");
	}
	printk("%s", PROMPT);
	vga.window->start_line = get_v_buffer_pos();
}
