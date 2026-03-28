#include <inc/kernel.h>
#include <inc/strings.h>

static void	clear_history()
{
	bzero(vga.window->history_buffer, HISTORY_BUFFER_SIZE);
	vga.window->history_current_index = -1;
	vga.window->history_last_index = 0;
}

/**
 * This function should:
 * 1. Take the first history command (until \0 is reached)
 * 2. Do a memmove from the start of the next command to the start of the buffer.
 */
static void	history_shift()
{
	char		*buffer;
	uint16_t	i;

	i = 0;
	buffer = vga.window->history_buffer;
	// go to the end of the first argument
	while (i < HISTORY_BUFFER_SIZE && buffer[i])
		i++;
	// go to the start of the next argument
	while (i < HISTORY_BUFFER_SIZE && !buffer[i])
		i++;
	if (i >= HISTORY_BUFFER_SIZE)
		return (clear_history());
	memmove(buffer, buffer + i, HISTORY_BUFFER_SIZE - i);
	bzero(buffer + HISTORY_BUFFER_SIZE - i, i);
	vga.window->history_last_index -= i;
	vga.window->history_current_index = vga.window->history_last_index;
}

/**
 * Append to the history the string.
 * If the history is too small to contains the string, it'll shift commands from the history until it has the space for the command.
 * If the size is greater than history_buffer_size, then the line is discarded
 */
static void	history_append(const char *string, uint16_t size)
{
	// char		*buffer;

	if (size <= 1 || size >= HISTORY_BUFFER_SIZE)
		return ;
	int i = 0;
	while (vga.window->history_last_index + size >= HISTORY_BUFFER_SIZE && i < 5)
	{
		// shift history
		history_shift();
		i++;
	}
	strlcpy(vga.window->history_buffer + vga.window->history_last_index, string, size);
	vga.window->history_last_index += size;
	vga.window->history_current_index = vga.window->history_last_index;
}

void	history_up() {
	// 1. Set the cursor to the start of the line
	// 2. Plot with printk to the screen the line in history
	// 3. Fill with spaces for vga buffer
	// 4. Fill with 0-s for window buffer.
	if (vga.window->history_current_index == -1)
		return ;

	uint16_t	start_index = get_start_of_line();
	uint16_t	end_index = get_end_of_line();

	// Donner un vrai role à current_history index (premier octet du dernier champs de l'historique).
	// -1 au début, 0 pour 1 element, puis si on ajoute un élément et que "test" est dans l'historique, index 5.
	strlcpy(
		// dest
		vga.window->w_buffer + start_index,
		// src
		vga.window->history_buffer + vga.window->history_current_index,
		// size
		end_index - start_index + 1
	);

	// replot window
}

	/*Test function for CPU exception 1 : Division by Zero*/
void	div0_command(const char *s, uint16_t size) {
	(void) s;
	(void) size;
	int a = 2 / 0;
	printk("%i\n", a);
}

void	print_stack_command(const char *args, uint16_t size) {
	if (!args)
		return ;
	char argument_copy[size + 1];
	strlcpy(argument_copy, args, size + 1);
	print_stack(argument_copy);
}

void	halt_command(const char *s, uint16_t size)
{
	(void) s;
	(void) size;
	printk("\nHalting the processor...\n");
	asm volatile ("hlt");
}

void	reboot_command(const char *s, uint16_t size)
{
	(void) s;
	(void) size;
	printk("Reboot command sent\n");
	reboot();
}

void	history_command(const char *s, uint16_t size)
{
	char		*buffer;
	uint16_t	i;
	int			printed;

	(void) s;
	(void) size;
	buffer = vga.window->history_buffer;
	i = 0;
	while (i < HISTORY_BUFFER_SIZE)
	{
		printed = printk("%s", buffer + i);
		if (printed == 0)
			return;
		put_char('\n');
		i += printed + 1;
	}
}

/**
 * Commands:
 * - halt: Send hlt instruction to the CPU
 * - reboot: Send tripple fault to the CPU
 * - clear: Clear the terminal - clear the current window buffer, and cursor position and simulate load_window call
 * - history: Get the terminal history (with last n entries as provided in parameter)
 * - help: Help page for the bash
 * - window <n>: Change the window to window n
 * - !!: Re-execute last history entry
 * - // ...
 * 
 * Arrow up:
 * - [First goes to the start of the line]
 * - Then go through the history up
 * 
 * Arrow down:
 * - [First goes to the end of the line (or the lines)]
 * - Then go through the history down
 * 
 */
void	execute_command(void)
{
	uint16_t	eof = get_end_of_line();
	uint16_t	sof = vga.window->start_line;
	uint16_t	size = eof - sof;
	char		readline[size + 1];
	uint16_t	*command = vga.v_buffer + sof;
	int			i;
	char		*commands_list_name[9] = {
		"halt",
		"reboot",
		"history",
		"div0",
		"stack",
		NULL
	};
	void	(*commands_list_functions[5])(const char *, uint16_t) = {
		halt_command,
		reboot_command,
		history_command,
		div0_command,
		print_stack_command,
		NULL
	};

	to_string(readline, command, size);
	readline[size] = 0;

	history_append(readline, size + 1);

		/*Getting command and arguments*/
	char		*command_name = NULL;
	char		*args_string = NULL;
	bool		eoc = false;
	for (size_t i = 0; readline[i]; i++) {
		if (readline[i] == ' ') {
			if (command_name) {
				readline[i] = 0;
				eoc = true;
			}
			continue;
		}
		if (!command_name)
			command_name = readline + i;
		else if (eoc) {
			args_string = readline + i;
			break;
		}
	}

	printk("\n");
	i = 0;
	while (commands_list_name[i] && strcmp(readline, commands_list_name[i]) != 0)
		i++;
	if (commands_list_name[i] && commands_list_functions[i])
		commands_list_functions[i](args_string, args_string ? strlen(args_string) : 0);
	else
		printk("Command not found\n");
	printk("%s", PROMPT);
	vga.window->start_line = get_v_buffer_pos();
}
