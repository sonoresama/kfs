#include "../inc/kernel.h"

static inline uint8_t	outb(uint16_t port, uint8_t value) {
	__asm__ volatile (
			"outb %b0, %w1"
			:
			: "a"(value), "Nd"(port)
			: "memory"
		);
}

void	cursor_update () {
	uint16_t pos = get_v_buffer_pos();
	outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8_t) (pos & 0xFF));
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8_t) ((pos >> 8) & 0xFF));
	if (vga.vim_mode == VIM_INSERT || vga.window->offset == vga.window->max_offset) {
		vga.window->cursor_xpos = vga.v_buffer_xpos;
		vga.window->cursor_ypos = vga.v_buffer_ypos;
	}
}

void	cursor_move_up() {
	if (vga.window->offset > 0 && vga.vim_mode == VIM_NORMAL)
		scroll_up();
}

void	cursor_move_down() {
	uint16_t last_row = VGA_ROWS + vga.window->offset;
	uint16_t c = vga.window->w_buffer[last_row * VGA_COLUMNS] & 0x00FF;
	if (c && vga.vim_mode == VIM_NORMAL)
		scroll_down();
}

void	cursor_move_left() {
	if (get_v_buffer_pos() > HEADER_SIZE * VGA_COLUMNS) {
		uint16_t	pos = get_v_buffer_pos();
		uint16_t	c = vga.v_buffer[pos - 1];
		if (!__get_char__(c) || vga.window->start_line == pos)
			return;
		else if (vga.v_buffer_xpos == 0) {
			vga.v_buffer_xpos = VGA_COLUMNS - 1;
			vga.v_buffer_ypos--;
		}
		else
			vga.v_buffer_xpos--;
		cursor_update();
	}
}

void	cursor_move_right() {
	uint16_t c = vga.v_buffer[get_v_buffer_pos()];
	if (!__get_char__(c))/* || __get_char__(c) == '\n')*/
		return;
	else if (vga.v_buffer_xpos == VGA_COLUMNS - 1) {
		vga.v_buffer_xpos = 0;
		vga.v_buffer_ypos++;
	}
	else
		vga.v_buffer_xpos++;
	cursor_update();
}

void	cursor_movement(uint8_t mov) {
	switch (mov) {
		case PC_ARROW_UP:
			cursor_move_up();
			break;
		case PC_ARROW_DOWN:
			cursor_move_down();
			break;
		case PC_ARROW_LEFT:
			cursor_move_left();
			break;
		case PC_ARROW_RIGHT:
			cursor_move_right();
			break;
	}
}
