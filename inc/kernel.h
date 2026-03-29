#ifndef KERNEL_H
# define KERNEL_H

# include <stdint.h>
# include <stddef.h>
# include <stdbool.h>
# include <stdarg.h>

#include <inc/multiboot.h>

	/*DEFINES*/
//GDT - Stack parameters
#define	STACK_SIZE			(256 * 1024)	//(256Kb stack)

//GDT - Access byte
#define ACCESS_PRESENT(x) 	(x << 7)
#define ACCESS_DPL(x)		(x << 5)
#define ACCESS_SYSTEM(x)	(x << 4)
#define ACCESS_EXEC(x)		(x << 3)
#define ACCESS_DC(x)		(x << 2)		//If set and exec not set (ie data segment), expand-down
#define ACCESS_RW(x)		(x << 1)		//If set, read-write
#define ACCESS_ACCESSED(x) 	(x << 0)		//Set by hardware --> set to 0

//GDT - Flags
#define FLAG_GRAN(x)		(x << 3)
#define FLAG_DB(x)			(x << 2)		//Should be set in 32-bits
#define FLAG_LONG(x)		(x << 1)		//Set Long mode -> set to 0
#define FLAG_AVL(x)			(x << 0)		//For software use -> set to 0

//GDT - Segments access bytes
#define ACCESS_KERNEL_CODE	\
							(ACCESS_PRESENT(1) | ACCESS_DPL(0) | ACCESS_SYSTEM(1) | \
							ACCESS_EXEC(1) | ACCESS_DC(0) | ACCESS_RW(0) | ACCESS_ACCESSED(0))
#define ACCESS_KERNEL_DATA	\
							(ACCESS_PRESENT(1) | ACCESS_DPL(0) | ACCESS_SYSTEM(1) | \
	 						ACCESS_EXEC(0) | ACCESS_DC(0) | ACCESS_RW(1) | ACCESS_ACCESSED(0))
#define ACCESS_KERNEL_STACK \
							(ACCESS_PRESENT(1) | ACCESS_DPL(0) | ACCESS_SYSTEM(1) | \
	 						ACCESS_EXEC(0) | ACCESS_DC(1) | ACCESS_RW(1) | ACCESS_ACCESSED(0))
#define ACCESS_USER_CODE	\
							(ACCESS_PRESENT(1) | ACCESS_DPL(3) | ACCESS_SYSTEM(1) | \
							ACCESS_EXEC(1) | ACCESS_DC(0) | ACCESS_RW(0) | ACCESS_ACCESSED(0))
#define ACCESS_USER_DATA	\
							(ACCESS_PRESENT(1) | ACCESS_DPL(3) | ACCESS_SYSTEM(1) | \
	 						ACCESS_EXEC(0) | ACCESS_DC(0) | ACCESS_RW(1) | ACCESS_ACCESSED(0))
#define ACCESS_USER_STACK	\
							(ACCESS_PRESENT(1) | ACCESS_DPL(3) | ACCESS_SYSTEM(1) | \
	 						ACCESS_EXEC(0) | ACCESS_DC(1) | ACCESS_RW(1) | ACCESS_ACCESSED(0))

//GDT - Default flags
#define	DEFAULT_FLAGS		(FLAG_GRAN(1) | FLAG_DB(1) | FLAG_LONG(0) | FLAG_AVL(0))
#define STACK_FLAGS			(FLAG_GRAN(0) | FLAG_DB(1) | FLAG_GRAN(0) | FLAG_GRAN(0)) //This define bytes granularity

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
# define PC_LSHIFT				0x2a
# define PC_RSHIFT				0x36
# define PC_LSHIFT_RELEASE		0xaa
# define PC_RSHIFT_RELEASE		0xb6
# define PC_KB_STATUS_PORT		0x64
# define PC_KB_DATA_PORT		0x60
# define PC_ESC					0x1b
# define PC_CAPS_LOCK			0x3a
# define PC_F1					0x3b
# define PC_F2					0x3c
# define PC_F3					0x3d
# define PC_CAPS_LOCK_RELEASE	0xba

//PIC Interrupts
#define	PIC_MASTER_COMMAND		0x20
#define	PIC_MASTER_DATA			0x21
#define	PIC_MASTER_OFFSET		0x20
#define	PIC_SLAVE_COMMAND		0xA0
#define	PIC_SLAVE_DATA			0xA1
#define	PIC_SLAVE_OFFSET		0x28
#define	PIC_EOI					0x20

//General Interrupts
#define TYPE_INTERRUPT			0x8E
#define TYPE_TRAP				0x8F

//Utility macros
# define __vga_attr__(bg, fg)	(bg << 4 | fg) /*sets the attribute (background and foreground) of a vga buffer pixel*/
# define __vga_entry__(c, attr)	(c | attr << 8) /*sets the value (c) of a vga buffer pixel*/
# define __get_char__(c)		(c & 0x00FF) /*returns value of vga buffer pixel*/
# define DEFAULT				__vga_attr__(VGA_BLACK, VGA_WHITE)

//Window parameters
# define PROMPT					">> "
# define HEADER_SIZE			1 /*Size of the window header*/
# define WINDOW_BUFFER_SIZE		VGA_BUFFER_SIZE * 20
# define HISTORY_BUFFER_SIZE	WINDOW_BUFFER_SIZE
# define VIM_INSERT				0
# define VIM_NORMAL				1

//printk log management
# define	KERN_SOH			"\001"
# define	KERN_EMERGE			KERN_SOH "0"
# define	KERN_ALERT			KERN_SOH "1"
# define	KERN_CRIT			KERN_SOH "2"
# define	KERN_ERR			KERN_SOH "3"
# define	KERN_WARNING		KERN_SOH "4"
# define	KERN_NOTICE			KERN_SOH "5"
# define	KERN_INFO			KERN_SOH "6"
# define	KERN_DEFAULT		KERN_SOH ""
# define	KERN_CONT			KERN_SOH "c"
/*# define	KERN_DEBUG		"7"*/

// Limts
# define	USHRT_MAX			65535

# define pr_fmt(fmt) 			fmt
# define pr_emerg(fmt, ...)		printk(KERN_EMERGE pr_fmt(fmt), __VA_ARGS__)
# define pr_alert(fmt, ...)		printk(KERN_ALERT pr_fmt(fmt), __VA_ARGS__)
# define pr_crit(fmt, ...)		printk(KERN_CRIT pr_fmt(fmt), __VA_ARGS__)
# define pr_err(fmt, ...)		printk(KERN_ERR pr_fmt(fmt), __VA_ARGS__)
# define pr_warn(fmt, ...)		printk(KERN_WARNING pr_fmt(fmt), __VA_ARGS__)
# define pr_notice(fmt, ...)	printk(KERN_NOTICE pr_fmt(fmt), __VA_ARGS__)
# define pr_info(fmt, ...)		printk(KERN_INFO pr_fmt(fmt), __VA_ARGS__)
# define pr_cont(fmt, ...)		printk(KERN_CONT pr_fmt(fmt), __VA_ARGS__)

# define CURRENT_LOG_LEVEL		4
# define RING_BUFFER_SIZE		8192

# define LEFT_SHIFT_PRESS		1
# define RIGHT_SHIFT_PRESS		2
# define CAPS_LOCK_ACTIVE		1
# define CAPS_FIRST_PRESS		2
# define first_capslock_press(v)	((v & CAPS_FIRST_PRESS) == CAPS_FIRST_PRESS)
# define is_capslock_actve(v)		((v & CAPS_LOCK_ACTIVE) == CAPS_LOCK_ACTIVE)

	/*STRUCTURES & VARIABLES*/

/*This structure holds the state of the program that created the INT that is push to the stack before calling exception handler (see isr.asm)*/
typedef struct {
    uint32_t gs, fs, es, ds;								/* pushed the segs last */
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;		/* pushed by 'pusha' */
    uint32_t int_no, err_code;								/* pushed by the the isr function */
    uint32_t eip, cs, eflags, useresp, ss;					/* pushed by the processor automatically */ 
}	regs_t;

struct s_window {
	uint16_t*			w_buffer;
	uint16_t			cursor_xpos;
	uint16_t			cursor_ypos;
	uint16_t			attr;
	int					offset;
	int					max_offset;
	int					num;
	uint16_t			start_line;
	//char				ring_buffer[RING_BUFFER_SIZE];
	char				*history_buffer;
	uint16_t			history_last_index;
	uint16_t			history_current_index;
};

struct s_vga {
	uint16_t*			v_buffer;
	struct	s_window	*window;
	uint16_t			v_buffer_xpos;
	uint16_t			v_buffer_ypos;
	int					vim_mode;
};

extern struct s_vga vga; /*This is the global variable that will be used in the program. La variable est definie dans 'kernel_main.c'*/

	/*FUNCTIONS PROTOTYPE*/
//kernel_main.c
void		kernel_main(multiboot_info_t *multiboot);

//gdt.c
uint32_t	init_gdt(multiboot_info_t *multiboot);
multiboot_memory_map_t	*get_mem_available(multiboot_info_t *multiboot);

//idt.c
void		init_idt();

//irq.c
void		pic_remap();
void		pic_send_eoi(uint8_t irq);

//window.c
void		load_window(int	num);
void		init_window(void);
void		refresh_window();
void		insert_char(uint8_t c);
void		delete_char();
void		scroll_down();
void		scroll_up();
void		new_line();
void		set_header();

//utils.c
uint16_t	get_v_buffer_pos();
uint16_t	get_w_buffer_pos();
uint16_t 	get_end_of_line();
uint16_t	get_start_of_line();
size_t		put_char(char c);
size_t		put_str(char* str);
size_t		put_nbr(int n);
size_t		put_unsigned_nbr(unsigned int nbr);
size_t		put_nbr_hexa(unsigned int n, char *base);
size_t		put_adress(void *ptr);
size_t		min(size_t a, size_t b);
void		write(const char *str, size_t len);
int			printk(const char *fmt, ...);
void		print_stack(char *args);
void		print_n_stack(int arg_size);
uint32_t	atoi(const char *nptr);

//cursos.c
void		cursor_update ();
void		cursor_movement(uint8_t mov);
void		cursor_move_up();
void		cursor_move_down();
void		cursor_move_left();
void		cursor_move_right();

//keyboard.c
void		handle_keyboard();

//shell.c
void		execute_command(void);
void		history_up(void);
void		history_down(void);

//boot.asm
void		reboot(void);

//panic.asm
void		panic(void);

	/*INLINE FUNCTIONS*/
static inline uint8_t	inb(uint16_t port) {
	uint8_t	result;
	__asm__ volatile (
			"inb %1, %0"
			: "=r"(result)
			: "Nd" (port)
			: "memory"
		);
	return result;
}

static void	outb(uint16_t port, uint8_t value) {
	__asm__ volatile (
			"outb %b0, %w1"
			:
			: "a"(value), "Nd"(port)
			: "memory"
		);
}

static inline void io_wait(void)
{
    outb(0x80, 0);
}

#endif
