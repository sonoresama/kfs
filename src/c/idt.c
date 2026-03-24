#include <inc/kernel.h>

//General Interrupts
#define TYPE_INTERRUPT			0x8E
#define TYPE_TRAP				0x8F

//IDT data
typedef struct __attribute__((packed)) {
	uint16_t	isr_low;
	uint16_t	code_selector;
	uint8_t		zero;
	uint8_t		type;
	uint16_t	isr_high;
}	idt_descriptor_t;

typedef struct __attribute__((packed)) {
	uint16_t	limit;
	uint32_t	address;
}	idtr_t;

static			idtr_t				idtr;
static			idt_descriptor_t	idt[256];
extern	void	load_idt(idtr_t	*idtr);

//ISR data
//All ISRs defined in isr.asm
	//CPU Interrupts
extern	void	isr_0();
extern	void	isr_1();
extern	void	isr_2();
extern	void	isr_3();
extern	void	isr_4();
extern	void	isr_5();
extern	void	isr_6();
extern	void	isr_7();
extern	void	isr_8();
extern	void	isr_9();
extern	void	isr_10();
extern	void	isr_11();
extern	void	isr_12();
extern	void	isr_13();
extern	void	isr_14();
extern	void	isr_15();
extern	void	isr_16();
extern	void	isr_17();
extern	void	isr_18();
extern	void	isr_19();
extern	void	isr_20();
extern	void	isr_21();
extern	void	isr_22();
extern	void	isr_23();
extern	void	isr_24();
extern	void	isr_25();
extern	void	isr_26();
extern	void	isr_27();
extern	void	isr_28();
extern	void	isr_29();
extern	void	isr_30();
extern	void	isr_31();

	//Hardware Interrupts
extern	void	isr_32();
extern	void	isr_33();

extern	void	set_only_keyboard_irq();


//IMPLEMENTATION
void	set_idt_entry(int index, void*	isr, uint16_t cs, uint8_t type) {
	idt[index].isr_low = (uint32_t)isr & 0x0000FFFF;
	idt[index].code_selector = cs;	//Kernel code selector in GDT
	idt[index].zero = 0;
	idt[index].type = type;
	idt[index].isr_high = (uint32_t)isr >> 16; 
}

void	init_isrs() {
		//CPU Interrupts
	set_idt_entry(0, isr_0, 0x08, TYPE_TRAP);
	set_idt_entry(1, isr_1, 0x08, TYPE_TRAP);
	set_idt_entry(2, isr_2, 0x08, TYPE_TRAP);
	set_idt_entry(3, isr_3, 0x08, TYPE_TRAP);
	set_idt_entry(4, isr_4, 0x08, TYPE_TRAP);
	set_idt_entry(5, isr_5, 0x08, TYPE_TRAP);
	set_idt_entry(6, isr_6, 0x08, TYPE_TRAP);
	set_idt_entry(7, isr_7, 0x08, TYPE_TRAP);
	set_idt_entry(8, isr_8, 0x08, TYPE_TRAP);
	set_idt_entry(9, isr_9, 0x08, TYPE_TRAP);
	set_idt_entry(10, isr_10, 0x08, TYPE_TRAP);
	set_idt_entry(11, isr_11, 0x08, TYPE_TRAP);
	set_idt_entry(12, isr_12, 0x08, TYPE_TRAP);
	set_idt_entry(13, isr_13, 0x08, TYPE_TRAP);
	set_idt_entry(14, isr_14, 0x08, TYPE_TRAP);
	set_idt_entry(15, isr_15, 0x08, TYPE_TRAP);
	set_idt_entry(16, isr_16, 0x08, TYPE_TRAP);
	set_idt_entry(17, isr_17, 0x08, TYPE_TRAP);
	set_idt_entry(18, isr_18, 0x08, TYPE_TRAP);
	set_idt_entry(19, isr_19, 0x08, TYPE_TRAP);
	set_idt_entry(20, isr_20, 0x08, TYPE_TRAP);
	set_idt_entry(21, isr_21, 0x08, TYPE_TRAP);
	set_idt_entry(22, isr_22, 0x08, TYPE_TRAP);
	set_idt_entry(23, isr_23, 0x08, TYPE_TRAP);
	set_idt_entry(24, isr_24, 0x08, TYPE_TRAP);
	set_idt_entry(25, isr_25, 0x08, TYPE_TRAP);
	set_idt_entry(26, isr_26, 0x08, TYPE_TRAP);
	set_idt_entry(27, isr_27, 0x08, TYPE_TRAP);
	set_idt_entry(28, isr_28, 0x08, TYPE_TRAP);
	set_idt_entry(29, isr_29, 0x08, TYPE_TRAP);
	set_idt_entry(30, isr_30, 0x08, TYPE_TRAP);
	set_idt_entry(31, isr_31, 0x08, TYPE_TRAP);

		//Hardware interrupts
	set_idt_entry(32, isr_32, 0x08, TYPE_INTERRUPT);		//IRQ1 -> keyboard
	set_idt_entry(33, isr_33, 0x08, TYPE_INTERRUPT);		//IRQ1 -> keyboard
}

void	init_idt() {
	init_isrs();
	pic_remap();
	set_only_keyboard_irq();
	idtr.limit		= (sizeof(idt_descriptor_t) * 256) - 1;
	idtr.address	= (uint32_t)&idt;
	load_idt(&idtr);
}
