#include <inc/kernel.h>

struct	s_vga vga;

void	kernel_main(uint32_t magic, multiboot_info_t *multiboot) {
	/*This should go after GDT setup --> here to be able to print for debugging*/
	init_window();

    if(magic != MULTIBOOT_BOOTLOADER_MAGIC) {
		return;
    }

    int i;
    for(i = 0; i < multiboot->mmap_length;
        i += sizeof(multiboot_memory_map_t))
    {
        multiboot_memory_map_t* mmmt =
            (multiboot_memory_map_t*) (multiboot->mmap_addr + i);

        printk("Start Addr :  %x\nLength : %x\nSize: %x\nType: %d\n",
            mmmt->addr_low, mmmt->len_low, mmmt->size, mmmt->type);
		printk("\n");
        if(mmmt->type == MULTIBOOT_MEMORY_AVAILABLE) {
			//Setup GDT / Stack
        }
    }

	//Printing stack and data addresses for debugging purpose
	printk("Magic addr : %p\nMultiboot addr : %p\nVga addr : %p\n",
			&magic, multiboot, &vga);
	handle_keyboard();
}
