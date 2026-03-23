#include <inc/kernel.h>

#define PIC_MASTER_COMMAND		0x20
#define PIC_MASTER_DATA			0x21
#define PIC_MASTER_OFFSET		0x20
#define PIC_SLAVE_COMMAND		0xA0
#define PIC_SLAVE_DATA			0xA1
#define PIC_SLAVE_OFFSET		0x28
#define	PIC_EOI					0x20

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

static			idtr_t			idtr;
static			idt_descriptor_t	idt[256];
extern	void	load_idt(idtr_t	*idtr);

void	set_idt_entry(int index, void*	isr, uint16_t cs, uint8_t type) {
	idt[index].isr_low = (uint32_t)isr & 0x0000FFFF;
	idt[index].code_selector = cs;	//Kernel code selector in GDT
	idt[index].zero = 0;
	idt[index].type = type;
	idt[index].isr_high = (uint32_t)isr >> 16; 
}

void	init_idt() {
	idtr.limit		= (sizeof(idt_descriptor_t) * 256) - 1;
	idtr.address	= (uint32_t)&idt;
	memset(&idt, 0, sizeof(idt_descriptor_t) * 256);
	load_idt(&idtr);
}

/*void pic_remap()*/
/*{*/
		/*//Init command (0x11)*/
    /*outb(PIC_MASTER_COMMAND, 0x11);*/
	/*io_wait();*/
	/*outb(PIC_SLAVE_COMMAND, 0x11);*/
	/*io_wait();*/
		/*//ICW2 -> vector offset (remapping IRQs 0-8 to 0x20-0x27 for master and IRQs 9-15 to 0x28-0x2f for slave)*/
	/*outb(PIC_MASTER_DATA, 0x20);*/
	/*io_wait();*/
	/*outb(PIC_SLAVE_DATA, 0x28);*/
	/*io_wait();*/
		/*//ICW3 -> Setting up cascade for master/slave*/
	/*outb(PIC_MASTER_DATA, 0x04);*/
	/*io_wait();*/
	/*outb(PIC_SLAVE_DATA, 0x02);*/
	/*io_wait();*/
		/*//ICW4 -> Env*/
	/*outb(PIC_MASTER_DATA, 0x01);*/
	/*io_wait();*/
	/*outb(PIC_SLAVE_DATA, 0x01);*/
	/*io_wait();*/
		/*//Unmask PICs*/
	/*outb(PIC_MASTER_DATA, 0x0);*/
	/*outb(PIC_SLAVE_DATA, 0x0);*/
/*}*/
