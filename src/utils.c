#include "../inc/kernel.h"

uint16_t	get_v_buffer_pos() {
	return vga.v_buffer_xpos + vga.v_buffer_ypos * VGA_COLUMNS;
}

uint16_t	get_w_buffer_pos() {
	return vga.window->cursor_xpos + VGA_COLUMNS * (vga.window->cursor_ypos + vga.window->offset);
}

size_t	strlen(char* str) {
	size_t	i = 0;
	while (str[i]){
		i++;
	}
	return i;
}

void	put_char(char c, char attr) {
	uint16_t	w_pos = get_w_buffer_pos();
	uint16_t	v_pos = get_v_buffer_pos();
	vga.window->w_buffer[w_pos] = __vga_entry__(c, attr);
	if (c == '\n' || c == '\r') {
		new_line(0);
	}
	else if (vga.v_buffer_xpos == VGA_COLUMNS - 1) {
		new_line(1);
	}

	else {
		vga.v_buffer[v_pos] = __vga_entry__(c, attr);
		vga.v_buffer_xpos++;
	}
	cursor_update(); /*This might be changed for optimization*/
}

void	put_str(char* str, char attr) {
	for (size_t i = 0; i < strlen(str); i++) {
		put_char(str[i], attr);
	}
}

void	put_nbr(int n, char attr)
{
	if (n == -2147483648)
	{
		put_str("-2147483648", attr);
		return ;
	}
	if (n < 0)
	{
		n = -n;
		put_char('-', attr);
	}
	if (n / 10)
		put_nbr(n / 10, attr);
	put_char(n % 10 + '0', attr);
}
