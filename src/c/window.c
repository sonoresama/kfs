#include <inc/kernel.h>
#include <inc/strings.h>

static uint16_t				w1_buffer[WINDOW_BUFFER_SIZE] = {0};
static uint16_t				w2_buffer[WINDOW_BUFFER_SIZE] = {0};
static uint16_t				w3_buffer[WINDOW_BUFFER_SIZE] = {0};
static char					w1_history_buffer[HISTORY_BUFFER_SIZE] = {0};
static char					w2_history_buffer[HISTORY_BUFFER_SIZE] = {0};
static char					w3_history_buffer[HISTORY_BUFFER_SIZE] = {0};
static struct s_window		windows[3] = {
	{ w1_buffer, 0, HEADER_SIZE, __vga_attr__(VGA_DARK_GRAY, VGA_WHITE), 0, 0, 0, 0, w1_history_buffer, 0, USHRT_MAX },
	{ w2_buffer, 0, HEADER_SIZE, __vga_attr__(VGA_DARK_GRAY, VGA_YELLOW), 0, 0, 1, 0, w2_history_buffer, 0, USHRT_MAX },
	{ w3_buffer, 0, HEADER_SIZE, __vga_attr__(VGA_DARK_GRAY, VGA_GREEN), 0, 0, 2, 0, w3_history_buffer, 0, USHRT_MAX }
};

void	print_header(char *str, char attr) {
	size_t	header_length;

	header_length = strlen(str);
	for (size_t i = 0; i < VGA_COLUMNS; i++) {
		if (i < header_length)
			vga.v_buffer[i] = __vga_entry__(str[i], attr);
		else
			vga.v_buffer[i] = __vga_entry__(' ', attr);
	}
}

void	set_header() {
	switch (vga.window->num) {
		case 0:
			print_header("                                   Hello w0                                     ", __vga_attr__(VGA_LIGHT_GRAY, VGA_BLACK));
			break;
		case 1:
			print_header("                                   Hello w1                                     ", __vga_attr__(VGA_LIGHT_GRAY, VGA_YELLOW));
			break;
		case 2:
			print_header("                                   Hello w2                                     ", __vga_attr__(VGA_LIGHT_GRAY, VGA_GREEN));
			break;
	}
}

/*Copies all data in the window buffer (considering the offset) into the vga buffer*/
void	refresh_window() {
		uint16_t c;
		for (int i = 0; i < VGA_COLUMNS * VGA_ROWS; i++) {
			c = vga.window->w_buffer[i + vga.window->offset * VGA_COLUMNS];
			if (__get_char__(c) == '\n' || __get_char__(c) == '\r')
				vga.v_buffer[i] = (c & 0xFF00) | 0;
			else
				vga.v_buffer[i] = c;
		}
		set_header();
}

/*Load a window to the current window and set cursor position*/
void	load_window(int	num) {
	if (num < 3) {
		vga.window = &windows[num];
		refresh_window();
		vga.v_buffer_xpos = vga.window->cursor_xpos;
		vga.v_buffer_ypos = vga.window->cursor_ypos;
		cursor_update();
	}
}

void	new_line() {
	vga.v_buffer_ypos++; vga.window->cursor_ypos++;
	vga.v_buffer_xpos = 0; vga.window->cursor_xpos = 0;
	if (vga.v_buffer_ypos >= VGA_ROWS) {
		vga.v_buffer_ypos--;
		scroll_down();
	}
}

uint16_t	get_end_of_line() {
	uint16_t i = get_v_buffer_pos();
	while (i < WINDOW_BUFFER_SIZE && __get_char__(vga.v_buffer[i]) != 0 && __get_char__(vga.v_buffer[i]) != '\n') {
		i++;
	}
	return i;
}

/**
 * This function will need to be refactor when the user could type '>> ' by itself.
 * 
 * Step 0 = nothing
 * Step 1 = ' '
 * Step 2 = '> '
 * Step 3 = '>> '
 */
uint16_t	get_start_of_line() {
	uint16_t	i = get_v_buffer_pos();
	char		step = 1;

	while (i > 0) {
		if ((!step && __get_char__(vga.v_buffer[i]) == ' ')
			|| (step && __get_char__(vga.v_buffer[i]) == '>')) {
			step++;
		} else
			step = 0;
		if (step >= 3)
			break;
		i--;
	}
	return i + step;
}

void	delete_char() {
	if (get_v_buffer_pos() == vga.window->start_line)
		return;
	uint16_t	eof = get_end_of_line();
	uint16_t	pos = get_v_buffer_pos();
	uint16_t	offset = vga.window->offset * VGA_COLUMNS;
	for (; pos != eof + 1; pos++) {
		vga.v_buffer[pos - 1] = vga.v_buffer[pos];
		vga.window->w_buffer[pos + offset - 1] = vga.window->w_buffer[pos + offset];
	}
	if (vga.v_buffer_xpos == 0)
	{
		vga.v_buffer_xpos = VGA_COLUMNS - 1; 
		vga.v_buffer_ypos--; 
	}
	else
		vga.v_buffer_xpos--; 
	cursor_update();
}

void	insert_char(uint8_t c) {
	uint16_t	eof = get_end_of_line();
	uint16_t	pos = get_v_buffer_pos();

	if (vga.v_buffer_xpos + eof - pos > 78)
		return ;

	uint16_t	offset = vga.window->offset * VGA_COLUMNS;
	for (; eof != pos; eof--) {
		vga.v_buffer[eof] = vga.v_buffer[eof - 1];
		vga.window->w_buffer[eof + offset] = vga.window->w_buffer[eof + offset - 1];
	}
	put_char(c);
}

void	scroll_down() {
	vga.window->offset++;
	refresh_window();
	vga.v_buffer_xpos = 0;
	while ((vga.v_buffer[get_v_buffer_pos()] & 0x00FF))
		vga.v_buffer_xpos++;
	if (vga.window->offset > vga.window->max_offset) {
		vga.window->max_offset = vga.window->offset;
	}
	cursor_update();
}

void	scroll_up() {
	vga.window->offset--;
	refresh_window();
	vga.v_buffer_xpos = 0;
	while ((vga.v_buffer[get_v_buffer_pos()] & 0x00FF))
		vga.v_buffer_xpos++;
	cursor_update();
}

void	init_window(void) {
	vga.v_buffer = (uint16_t*) VGA_BUFFER;
	for (int i = 0; i < WINDOW_BUFFER_SIZE; i++) {
		windows[0].w_buffer[i] = __vga_entry__(0, windows[0].attr);
		windows[1].w_buffer[i] = __vga_entry__(0, windows[1].attr);
		windows[2].w_buffer[i] = __vga_entry__(0, windows[2].attr);
	}
	for (int i = 0; i < 3; i++) {
		windows[i].start_line = HEADER_SIZE * VGA_COLUMNS + strlen(PROMPT);
		load_window(i);
		put_str(PROMPT);
	}
	vga.vim_mode = VIM_INSERT;
	load_window(0);
}
