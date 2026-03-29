#include <inc/kernel.h>
#include <inc/strings.h>

static void	clear_history()
{
	bzero(vga.window->history_buffer, HISTORY_BUFFER_SIZE);
	vga.window->history_current_index = USHRT_MAX;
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
	if (vga.window->history_current_index != 0 && vga.window->history_current_index != USHRT_MAX)
		vga.window->history_current_index -= i;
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
	// go to the start of the last element in history
	vga.window->history_current_index = vga.window->history_last_index - size;
}

void	history_up(void) {
	uint16_t	start_index = get_start_of_line();
	uint16_t	vga_index = get_v_buffer_pos();

	// Set cursor to the start of the line
	if (start_index != vga_index)
	{
		vga.v_buffer_xpos = start_index % VGA_COLUMNS;
		vga.v_buffer_ypos = start_index / VGA_COLUMNS;
		cursor_update();
		return ;
	}


	if (vga.window->history_current_index == USHRT_MAX)
		return ;

	uint16_t	end_index = get_end_of_line();
	uint16_t	current_line_size = end_index - start_index + 1;
	uint16_t	history_line_size = strlen(vga.window->history_buffer + vga.window->history_current_index);
	uint16_t 	i = 0;

	printk("%s", vga.window->history_buffer + vga.window->history_current_index);

	// If the new line take less space than the previous one
	if (history_line_size < current_line_size) {
		uint16_t	*vga_buffer = vga.v_buffer + get_v_buffer_pos();
		uint16_t	*window_buffer = vga.window->w_buffer + get_w_buffer_pos();
		while (i + history_line_size < current_line_size)
		{
			vga_buffer[i] = __vga_entry__(0, vga.window->attr);
			window_buffer[i] = __vga_entry__(0, vga.window->attr);
			i++;
		}
	}

	if (vga.window->history_current_index < 2)
	{
		vga.window->history_current_index = USHRT_MAX;
		return ;
	}

	// update the history_current_index - for the moment it points
	// to the first char of the current line, so we need to go back twice (first char of previous argument)
	i = vga.window->history_current_index - 2;
	while (i > 0 && *(vga.window->history_buffer + i))
		i--;
	if (i == 0)
	{
		if (*vga.window->history_buffer)
			vga.window->history_current_index = 0;
		else
			vga.window->history_current_index = USHRT_MAX;
	} else {
		vga.window->history_current_index = i + 1;
	}
}


void	history_down(void) {
	uint16_t	end_index = get_end_of_line();
	uint16_t	vga_index = get_v_buffer_pos();

	// Set cursor to the start of the line
	if (end_index != vga_index)
	{
		vga.v_buffer_xpos = end_index % VGA_COLUMNS;
		vga.v_buffer_ypos = end_index / VGA_COLUMNS;
		cursor_update();
		return ;
	}

	// go to the end of the next word, reach the \0,
	// if the char + 1 is a \0 we cannot go further
	uint16_t	i = vga.window->history_current_index;
	// if i = -1 (so we reach the top of the history)
	// start at the first char of the current prompt.
	if (i == USHRT_MAX)
		i = 0;
	while (i < HISTORY_BUFFER_SIZE && vga.window->history_buffer[i])
		i++;
	// no word further
	if (i + 1 >= HISTORY_BUFFER_SIZE || vga.window->history_buffer[i + 1] == 0)
		return ;

	vga.window->history_current_index = i + 1;

	uint16_t	start_index = get_start_of_line();
	uint16_t	current_line_size = end_index - start_index + 1;
	uint16_t	history_line_size = strlen(vga.window->history_buffer + vga.window->history_current_index);
			 	i = 0;

	// we should set the cursor at the start of the line...
	vga.v_buffer_xpos = start_index % VGA_COLUMNS;
	vga.v_buffer_ypos = start_index / VGA_COLUMNS;

	printk("%s", vga.window->history_buffer + vga.window->history_current_index);

	// If the new line take less space than the previous one
	if (history_line_size < current_line_size) {
		uint16_t	*vga_buffer = vga.v_buffer + get_v_buffer_pos();
		uint16_t	*window_buffer = vga.window->w_buffer + get_w_buffer_pos();
		while (i + history_line_size < current_line_size)
		{
			vga_buffer[i] = __vga_entry__(0, vga.window->attr);
			window_buffer[i] = __vga_entry__(0, vga.window->attr);
			i++;
		}
	}
}

	/*Test function for CPU exception 1 : Division by Zero*/
void	div0_command(const char *s, uint16_t size) {
	(void) s;
	(void) size;
	int b = 0;
	int a = 2 / b;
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

/**
 * The history command will display the history of if `-c` argument is encountered, it'll clear the history
 * parsed = 0 => in argument ([^\s])
 * parsed = 1 => - encountered
 * parsed = 2 => c encountered
 * parsed = 3 => space encountered
 */
void	history_command(const char *args, uint16_t size)
{
	char		*buffer;
	int			printed;
	uint16_t	i;
	uint8_t		parsed;

	i = 0;
	parsed = 3;
	while (i < size && args[i])
	{
		if (args[i] == '-' && parsed == 3)
			parsed = 1;
		else if (args[i] == 'c' && parsed == 1)
			parsed = 2;
		else if ((args[i] == ' ' || args[i] == '\n') && parsed == 2)
			break;
		else if (args[i] == ' ')
			parsed = 3;
		else
			parsed = 0;
		i++;
	}

	if (parsed == 2)
	{
		clear_history();
		printk("History is cleared!\n");
	}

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

void	clear_command(const char *s, uint16_t size)
{
	(void) s;
	(void) size;

	int i;
	for (i = 0; i < WINDOW_BUFFER_SIZE; i++) {
		vga.window->w_buffer[i] = __vga_entry__(0, vga.window->attr);
	}

	for (i = 0; i < VGA_BUFFER_SIZE; i++) {
		vga.v_buffer[i] = __vga_entry__(0, vga.window->attr);
	}

	vga.v_buffer_xpos = 0;
	vga.v_buffer_ypos = HEADER_SIZE;
	vga.window->max_offset = 0;
	vga.window->offset = 0;
	vga.window->cursor_xpos = 0;
	vga.window->cursor_ypos = HEADER_SIZE;
	vga.window->start_line = HEADER_SIZE * VGA_COLUMNS + strlen(PROMPT);

	set_header();

	cursor_update();
}

void	change_window(const char *arg, uint16_t size)
{
	(void) size;
	if (!arg) {
		printk("Invalid window. Usage: window <1/2/3>.\n");
		return ;
	}
	int result = atoi(arg);
	if (result > 3 || result < 1)
	{
		printk("Invalid window. Please select a window between 1 and 3.\n");
		return ;
	}
	// plot the prompt before switching window. Otherwise we'll have two prompt on the same window
	printk("%s", PROMPT);
	load_window(result - 1);
}

/**
 * Print args separate by one space with new line.
 * 
 * status = 0: string
 * status = 1: space
 */
void	echo_command(const char *arg, uint16_t size)
{
	char	status = 0;
	for (int i = 0; i < size; i++) {
		if (arg[i] != ' ') {
			if (status == 1)
				write(" ", 1);
			write(arg + i, 1);
			status = 0;
		} else {
			status = 1;
		}
	}
	write("\n", 1);
}

void	panic_command(const char *a, uint16_t s)
{
	(void) a;
	(void) s;
	panic();
}

void	help_command(const char *a, uint16_t s)
{
	(void) a;
	(void) s;

	printk("Available commands:\n");
	printk("- help:           This little thing\n");
	printk("- halt:           Send hlt instruction to the CPU\n");
	printk("- reboot:         Reboot the computer\n");
	printk("- clear:          Clear the current window\n");
	printk("- history [-c]:   Display or clear the shell history\n");
	printk("- div0:           Try to make a division by 0 (IDT)\n");
	printk("- stack <n>:      Display n elements in the stack.\n");
	printk("- window <n>:     Change to window n (between 1 and 3)\n");
	printk("- echo [...args]: Print each args separated by one space with new line\n");
	printk("- panic:          Simulate kernel panic\n");
}

/**
 * Commands:
 * - halt: Send hlt instruction to the CPU
 * - reboot: Send tripple fault to the CPU
 * - clear: Clear the terminal - clear the current window buffer, and cursor position and simulate load_window call
 * - history: Get the terminal history (with last n entries as provided in parameter)
 * - help: Help page for the bash
 * - window <n>: Change the window to window n
 * - !!: Expend last history entry (if we can do it) -> delayed for kfs-3 probably
 * - echo: Echo a string with one space between each arguments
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
	char		*commands_list_name[] = {
		"halt",
		"reboot",
		"history",
		"div0",
		"stack",
		"clear",
		"window",
		"echo",
		"help",
		"panic",
		NULL
	};
	void	(*commands_list_functions[])(const char *, uint16_t) = {
		halt_command,
		reboot_command,
		history_command,
		div0_command,
		print_stack_command,
		clear_command,
		change_window,
		echo_command,
		help_command,
		panic_command,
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
	if (strcmp(readline, "window") != 0)
		printk("%s", PROMPT);
	vga.window->start_line = get_v_buffer_pos();
}
