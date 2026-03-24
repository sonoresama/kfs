#include <inc/kernel.h>

//PIC Interrupts
#define	PIC_MASTER_COMMAND		0x20
#define	PIC_MASTER_DATA			0x21
#define	PIC_MASTER_OFFSET		0x20
#define	PIC_SLAVE_COMMAND		0xA0
#define	PIC_SLAVE_DATA			0xA1
#define	PIC_SLAVE_OFFSET		0x28
#define	PIC_EOI					0x20

//Send an EOI signal to the PIC
void pic_send_eoi(uint8_t irq)
{
	if(irq >= 8)
		outb(PIC_SLAVE_COMMAND, PIC_EOI);
	outb(PIC_MASTER_COMMAND,PIC_EOI);
}

void	set_only_keyboard_irq() {
	outb(PIC_MASTER_COMMAND, 0xFD);
	outb(PIC_SLAVE_COMMAND, 0xFF);
}

//Initialise PIC and remaps IRQs to available IDT entries
void pic_remap()
{
		//Init command (0x11)
	outb(PIC_MASTER_COMMAND, 0x11);
	io_wait();
	outb(PIC_SLAVE_COMMAND, 0x11);
	io_wait();
		//ICW2 -> vector offset (remapping IRQs 0-8 to 0x20-0x27 for master and IRQs 9-15 to 0x28-0x2f for slave)
	outb(PIC_MASTER_DATA, 0x20);
	io_wait();
	outb(PIC_SLAVE_DATA, 0x28);
	io_wait();
		//ICW3 -> Setting up cascade for master/slave
	outb(PIC_MASTER_DATA, 0x04);
	io_wait();
	outb(PIC_SLAVE_DATA, 0x02);
	io_wait();
		//ICW4 -> Env
	outb(PIC_MASTER_DATA, 0x01);
	io_wait();
	outb(PIC_SLAVE_DATA, 0x01);
	io_wait();
		//Unmask PICs
	outb(PIC_MASTER_DATA, 0x0);
	outb(PIC_SLAVE_DATA, 0x0);
}

void	_handle_keyboard() {
	pic_send_eoi(0);
	printk("Interrupt\n");
}

void	irq_handler(regs_t	*esp) {
	printk("IRQ\n");
	switch (esp->int_no) {
		case 33:
			_handle_keyboard();
			break;
		default:
			printk("IRQ - default\n");
			break;
	}
}
