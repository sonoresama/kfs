#include <inc/kernel.h>

//GDT - Utils
#define	GDT_ADDRESS			0x00000800
#define	GDT_ENTRIES			7

typedef struct __attribute__((packed)) {
	uint16_t	limit_low;
	uint16_t	base_low;
	uint8_t		base_mid;
	uint8_t		access;
	uint8_t		limit_flags;
	uint8_t		base_high;
} gdt_descriptor_t;

typedef struct __attribute__((packed)) {
	uint16_t	limit;
	uint32_t	address;
} gdtr_t;

extern	void	load_gdt(gdtr_t	*gdtr);


static	gdt_descriptor_t	*gdt = (gdt_descriptor_t *)GDT_ADDRESS;
static	gdtr_t			gdtr;

void	set_gdt_entry(int index, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags) {
	gdt[index].limit_low	= limit & 0x0000FFFF; 
	gdt[index].base_low		= base & 0x0000FFFF;
	gdt[index].base_mid		= base & 0x00FF0000;
	gdt[index].access		= access;
	gdt[index].limit_flags	= ( (limit >> 16) & 0x0F ) | ( (flags & 0x0F) << 4 ); //Get the 16bits upper part of the limit; only keep 4 lower bits (limit is 20bits);
																				  //add flags by getting the 4 lower bits (as flags is unint8_t but we only care about the 4 bits) then shift to leave space to the limit bits
	gdt[index].base_high	= base & 0xFF000000;
}

uint32_t	init_gdt(multiboot_info_t *multiboot) {
	multiboot_memory_map_t	*mmap = get_mem_available(multiboot);

		//Setting up stack boundaries from the available memory given by multiboot
	uint32_t	stack_top = (uint32_t)mmap->addr_low + (uint32_t)mmap->len_low - 1;
	uint32_t	stack_limit = stack_top - STACK_SIZE - 1;

	set_gdt_entry(0, 0, 0, 0, 0);
	set_gdt_entry(1, 0, 0xFFFFF, ACCESS_KERNEL_CODE, DEFAULT_FLAGS);
	set_gdt_entry(2, 0, 0xFFFFF, ACCESS_KERNEL_DATA, DEFAULT_FLAGS);
	set_gdt_entry(3, 0, stack_limit, ACCESS_KERNEL_STACK, STACK_FLAGS);
	set_gdt_entry(4, 0, 0xFFFFF, ACCESS_USER_CODE, DEFAULT_FLAGS);
	set_gdt_entry(5, 0, 0xFFFFF, ACCESS_USER_DATA, DEFAULT_FLAGS);
	set_gdt_entry(6, 0, stack_limit, ACCESS_USER_STACK, STACK_FLAGS);

	gdtr.limit		= (sizeof(gdt_descriptor_t) * GDT_ENTRIES) - 1;
	gdtr.address	= GDT_ADDRESS;

	load_gdt(&gdtr);
	return	stack_top;
}
