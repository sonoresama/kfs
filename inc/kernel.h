#ifndef KERNEL_H
# define KERNEL_H

# include <stdint.h>
# include <stddef.h>
# include <stdbool.h>

	/*DEFINES*/
//VGA parameters
# define VGA_BUFFER				0xB8000
# define VGA_COLUMNS			80
# define VGA_ROWS				25
# define VGA_BUFFER_SIZE		VGA_COLUMNS * VGA_ROWS
# define VGA_BUFFER_START		HEADER_SIZE * VGA_COLUMNS
# define VGA_BLACK        		0
# define VGA_BLUE         		1
# define VGA_GREEN        		2
# define VGA_CYAN         		3
# define VGA_RED          		4
# define VGA_MAGENTA      		5
# define VGA_BROWN        		6
# define VGA_LIGHT_GRAY   		7
# define VGA_DARK_GRAY    		8
# define VGA_LIGHT_BLUE   		9
# define VGA_LIGHT_GREEN  		10
# define VGA_LIGHT_CYAN   		11
# define VGA_LIGHT_RED    		12
# define VGA_LIGHT_MAGENTA		13
# define VGA_YELLOW				14
# define VGA_WHITE				15

# define PC_ARROW_UP			1
# define PC_ARROW_DOWN			2
# define PC_ARROW_LEFT			3
# define PC_ARROW_RIGHT			4
# define PC_STATUS_PORT			0x64
# define PC_DATA_PORT			0x60
# define PC_ESC					0x1b
# define PC_CAPS_LOCK			0x3a
# define PC_F1					0x3b
# define PC_F2					0x3c
# define PC_F3					0x3d

//Utility macros
# define __vga_attr__(bg, fg)	(bg << 4 | fg) /*sets the attribute (background and foreground) of a vga buffer pixel*/
# define __vga_entry__(c, attr)	(c | attr << 8) /*sets the value (c) of a vga buffer pixel*/
# define __get_char__(c)		(c & 0x00FF) /*returns value of vga buffer pixel*/
# define DEFAULT				__vga_attr__(VGA_BLACK, VGA_WHITE)

//Window parameters
# define PROMPT					">> "
# define HEADER_SIZE			1 /*Size of the window header*/
# define WINDOW_BUFFER_SIZE		VGA_COLUMNS * VGA_ROWS * 2
# define VIM_INSERT				0
# define VIM_NORMAL				1


	/*STRUCTURES*/
struct s_window {
	uint16_t*			w_buffer;
	uint16_t			cursor_xpos;
	uint16_t			cursor_ypos;
	uint16_t			attr;
	int					offset;
	int					max_offset;
	int					num;
	uint16_t			start_line;
};

struct s_vga {
	uint16_t*			v_buffer;
	struct	s_window	*window;
	uint16_t			v_buffer_xpos;
	uint16_t			v_buffer_ypos;
	int					vim_mode;
};

extern struct s_vga vga; /*This is the global variable that will be used in the program. La variable est definie dans 'kernel_main.c'*/

	/*FUNCTIONS*/
//kernel_main.c
void		kernel_main(unsigned int magic, unsigned int* multiboot);

//window.c
void		load_window(int	num);
void		init_window(void);
void		refresh_window();
void		insert_char(uint8_t c);
void		delete_char();
void		scroll_down();
void		scroll_up();
void		new_line(int arg);

//utils.c
size_t		strlen(char* str);
uint16_t	get_v_buffer_pos();
uint16_t	get_w_buffer_pos();
uint16_t 	get_end_of_line();
void		put_char(char c, char attr);
void		put_str(char* str, char attr);
void		put_nbr(int n, char attr);

//cursos.c
void		cursor_update ();
void		cursor_movement(uint8_t mov);
void		cursor_move_up();
void		cursor_move_down();
void		cursor_move_left();
void		cursor_move_right();

//keyboard.c
void		handle_keyboard();

#endif
