#include <inc/kernel.h>

//Access byte
#define ACCESS_PRESENT(x) 	(x << 7)
#define ACCESS_DPL(x)		(x << 5)
#define ACCESS_SYSTEM(x)	(x << 4)
#define ACCESS_EXEC(x)		(x << 3)
#define ACCESS_DC(x)		(x << 2) //If set and exec not set (ie data segment), expand-down
#define ACCESS_RW(x)		(x << 1) //If set, read-write
#define ACCESS_ACCESSED 	(x << 0) //Set by hardware --> set to 0

//Flags
#define FLAG_GRAN(x)		(x << 3)
#define FLAG_DB(x)			(x << 2) //Should be set in 32-bits
#define FLAG_LONG			(x << 1) //Set Long mode -> set to 0
#define FLAG_AVL(x)			(x << 0) //For software use -> set to 0

//Segments access bytes
#define ACCESS_KERNEL_CODE	\
							(ACCESS_PRESENT(1) | ACCESS_DPL(0) | ACCESS_SYSTEM(1) | \
							ACCESS_EXEC(1) | ACCESS_DC(0) | ACCESS_RW(0) | ACCESS_ACCESSED(0))
#define ACCESS_KERNEL_DATA	\
							(ACCESS_PRESENT(1) | ACCESS_DPL(0) | ACCESS_SYSTEM(1) | \
	 						ACCESS_EXEC(0) | ACCESS_DC(0) | ACCESS_RW(1) | ACCESS_ACCESSED(0))
#define ACCESS_KERNEL_STACK 0
#define ACCESS_USER_CODE	\
							(ACCESS_PRESENT(1) | ACCESS_DPL(3) | ACCESS_SYSTEM(1) | \
							ACCESS_EXEC(1) | ACCESS_DC(0) | ACCESS_RW(0) | ACCESS_ACCESSED(0))
#define ACCESS_USER_DATA	\
							(ACCESS_PRESENT(1) | ACCESS_DPL(3) | ACCESS_SYSTEM(1) | \
	 						ACCESS_EXEC(0) | ACCESS_DC(0) | ACCESS_RW(1) | ACCESS_ACCESSED(0))
#define ACCESS_USER_STACK	0

//Default flags
#define	DEFAULT_FLAGS		(FLAG_GRAN(1) | FLAG_DB(1) | FLAG_LONG(0) | FLAG_AVL(0))

//Utils
#define	GDT_ADDRESS			0x00000800
#define	GDT_ENTRIES			5


typedef struct __attribute__((packed)) {
	uint16_t	limit_low;
	uint16_t	base_low;
	uint8_t		base_mid;
	uint8_t		access;
	uint8_t		limit_flags;
	uint8_t		base_high;
} t_descriptor;

typedef struct __attribute__((packed)) {
	uint16_t	limit;
	uint32_t	address;
} t_gdtr;

static	t_descriptor	*gdt = (t_descriptor *)GDT_ADDRESS;
static	t_gdtr			gdtr;

extern	void	load_gdt(t_gdtr	*gdtr);

void	set_gdt_entry(int index, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags) {
	gdt[index].limit_low	= limit & 0x0000FFFF; 
	gdt[index].base_low		= base & 0x0000FFFF;
	gdt[index].base_mid		= base & 0x00FF0000;
	gdt[index].access		= access;
	gdt[index].limit_flags	= ( (limit >> 16) & 0x0F ) | ( (flags & 0x0F) << 4 ); //Get the 16bits upper part of the limit; only keep 4 lower bits (limit is 20bits);
																				  //add flags by getting the 4 lower bits (as flags is unint8_t but we only care about the 4 bits) then shift to leave space to the limit bits
	gdt[index].base_high	= base & 0xFF000000;
}

void	init_gdt(void) {
	set_gdt_entry(0, 0, 0, 0, 0);
	set_gdt_entry(1, 0, 0xFFFFF, ACCESS_KERNEL_CODE, DEFAULT_FLAGS);
	set_gdt_entry(2, 0, 0xFFFFF, ACCESS_KERNEL_DATA, DEFAULT_FLAGS);
	set_gdt_entry(3, 0, 0xFFFFF, ACCESS_USER_CODE, DEFAULT_FLAGS);
	set_gdt_entry(4, 0, 0xFFFFF, ACCESS_USER_DATA, DEFAULT_FLAGS);

	gdtr.limit	= (sizeof(t_descriptor) * GDT_ENTRIES) - 1;
	gdtr.base	= GDT_ADDRESS;

	load_gdt(&gdtr);
}
