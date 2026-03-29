#include <inc/kernel.h>
#include <inc/strings.h>

static	char scancode_to_ascii_basic[216] = {0};
static	char scancode_to_ascii_extended[216] = {0};

void	init_ascii_basic(char* scancode_to_ascii_basic) {
	scancode_to_ascii_basic[0x01] =  PC_ESC;
	scancode_to_ascii_basic[0x02] =  '1';
	scancode_to_ascii_basic[0x03] =  '2';
	scancode_to_ascii_basic[0x04] =  '3';
	scancode_to_ascii_basic[0x05] =  '4';
	scancode_to_ascii_basic[0x06] =  '5';
	scancode_to_ascii_basic[0x07] =  '6';
	scancode_to_ascii_basic[0x08] =  '7';
	scancode_to_ascii_basic[0x09] =  '8';
	scancode_to_ascii_basic[0x0a] =  '9';
	scancode_to_ascii_basic[0x0b] =  '0';
	scancode_to_ascii_basic[0x0c] =  '-';
	scancode_to_ascii_basic[0x0d] =  '=';
	scancode_to_ascii_basic[0x0e] =  '\b';
	scancode_to_ascii_basic[0x0f] =  '\t';
	scancode_to_ascii_basic[0x10] =  'q';
	scancode_to_ascii_basic[0x11] =  'w';
	scancode_to_ascii_basic[0x12] =  'e';
	scancode_to_ascii_basic[0x13] =  'r';
	scancode_to_ascii_basic[0x14] =  't';
	scancode_to_ascii_basic[0x15] =  'y';
	scancode_to_ascii_basic[0x16] =  'u';
	scancode_to_ascii_basic[0x17] =  'i';
	scancode_to_ascii_basic[0x18] =  'o';
	scancode_to_ascii_basic[0x19] =  'p';
	scancode_to_ascii_basic[0x1a] =  '[';
	scancode_to_ascii_basic[0x1b] =  ']';
	scancode_to_ascii_basic[0x1c] =  '\n';
	scancode_to_ascii_basic[0x1d] =  0;
	scancode_to_ascii_basic[0x1e] =  'a';
	scancode_to_ascii_basic[0x1f] =  's';
	scancode_to_ascii_basic[0x20] =  'd';
	scancode_to_ascii_basic[0x21] =  'f';
	scancode_to_ascii_basic[0x22] =  'g';
	scancode_to_ascii_basic[0x23] =  'h';
	scancode_to_ascii_basic[0x24] =  'j';
	scancode_to_ascii_basic[0x25] =  'k';
	scancode_to_ascii_basic[0x26] =  'l';
	scancode_to_ascii_basic[0x27] =  ';';
	scancode_to_ascii_basic[0x28] =  '\'';
	scancode_to_ascii_basic[0x29] =  '`';
	scancode_to_ascii_basic[0x2a] =  0;
	scancode_to_ascii_basic[0x2b] =  '\\';
	scancode_to_ascii_basic[0x2c] =  'z';
	scancode_to_ascii_basic[0x2d] =  'x';
	scancode_to_ascii_basic[0x2e] =  'c';
	scancode_to_ascii_basic[0x2f] =  'v';
	scancode_to_ascii_basic[0x30] =  'b';
	scancode_to_ascii_basic[0x31] =  'n';
	scancode_to_ascii_basic[0x32] =  'm';
	scancode_to_ascii_basic[0x33] =  ',';
	scancode_to_ascii_basic[0x34] =  '.';
	scancode_to_ascii_basic[0x35] =  '/';
	scancode_to_ascii_basic[0x36] =  0;
	scancode_to_ascii_basic[0x37] =  0;
	scancode_to_ascii_basic[0x38] =  0;
	scancode_to_ascii_basic[0x39] =  ' ';
	scancode_to_ascii_basic[0x3a] =  0;
	scancode_to_ascii_basic[0x3b] =  PC_F1;
	scancode_to_ascii_basic[0x3c] =  PC_F2;
	scancode_to_ascii_basic[0x3d] =  PC_F3;
	scancode_to_ascii_basic[0xaa] =	 0;
	scancode_to_ascii_basic[0xb6] =	 0;
	scancode_to_ascii_basic[0xba] =	 0;
}

void	init_ascii_extended(char* scancode_to_ascii_extended) {
	scancode_to_ascii_extended[0x48] = PC_ARROW_UP;
	scancode_to_ascii_extended[0x4B] = PC_ARROW_LEFT;
	scancode_to_ascii_extended[0x4D] = PC_ARROW_RIGHT;
	scancode_to_ascii_extended[0x50] = PC_ARROW_DOWN;
}

void	switch_to_insert_mode() {
	vga.vim_mode = VIM_INSERT;
	vga.window->offset = vga.window->max_offset;
	refresh_window();
	vga.v_buffer_xpos = vga.window->cursor_xpos;
	vga.v_buffer_ypos = vga.window->cursor_ypos;
	cursor_update();
}

void	handle_basic_input(uint8_t c) {
	if (vga.vim_mode == VIM_NORMAL) {
		switch (c) {
			case 'h':
				cursor_move_left();
				break;
			case 'j':
				cursor_move_down();
				break;
			case 'k':
				cursor_move_up();
				break;
			case 'l':
				cursor_move_right();
				break;
			case 'i':
				switch_to_insert_mode();
				break;
			case 'q':
				load_window(0);
				break;
			case 'w':
				load_window(1);
				break;
			case 'e':
				load_window(2);
				break;
		}
	}
	else {
		switch(c) {
			case '\b':
				delete_char();
				break;
			case PC_ESC:
				vga.vim_mode = VIM_NORMAL;
				break;
			case '\n':
				execute_command();
				break;
			default:
				if (isascii(c))
					insert_char(c);
				break;
		}
	}
}

void	handle_extended_input(uint8_t c) {
	if (c == PC_ARROW_UP)
		return (history_up());
	if (c == PC_ARROW_DOWN)
		return (history_down());
	cursor_movement(c);
}

void	handle_keyboard() {
	static uint8_t	extended_byte = false;
	static uint8_t	caps_lock = 0;
	static uint8_t	shift = 0;

	init_ascii_basic(scancode_to_ascii_basic);
	init_ascii_extended(scancode_to_ascii_extended);

	uint8_t key;
	key = inb(PC_KB_DATA_PORT);
	switch ( key ) {
		case 0xE0:
			extended_byte = true;
			break;
		default:
			if (key > 215)
			{
				extended_byte = false;
				break;
			}
			uint8_t	c = (extended_byte)
				? scancode_to_ascii_extended[key]
				: scancode_to_ascii_basic[key];
			// press and disabled == activate and set first_capslock_press
			// press and enabled == do nothing
			// release and disabled == do nothing and disable first_capslock_press
			// release and enabled AND !first_press == desactivate
			if (key == PC_CAPS_LOCK && caps_lock == 0) {
				caps_lock = CAPS_LOCK_ACTIVE | CAPS_FIRST_PRESS;
			} else if (key == PC_CAPS_LOCK_RELEASE) {
				if (first_capslock_press(caps_lock))
					caps_lock = CAPS_LOCK_ACTIVE;
				else
					caps_lock = 0;
			} else if (key == PC_LSHIFT)
				shift |= LEFT_SHIFT_PRESS;
			else if (key == PC_RSHIFT)
				shift |= RIGHT_SHIFT_PRESS;
			else if (key == PC_LSHIFT_RELEASE)
				shift &= RIGHT_SHIFT_PRESS;
			else if (key == PC_RSHIFT_RELEASE)
				shift &= LEFT_SHIFT_PRESS;
			else if ((is_capslock_actve(caps_lock) ^ (shift != 0)) == 1) {
				// if capslock or shift are enabled but not both
				c = toupper(c);
			}
			if (extended_byte) {
				if (c) {
					handle_extended_input(c);
				}
				extended_byte = false;
			}
			else if (c) {
				handle_basic_input(c);
			}
	}
}
