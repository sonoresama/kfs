DEBUG_BREAK = load_gdt

OBJ_DIR = obj/
 
######################
CC = gcc
 #CC = /home/tito/opt/cross/bin/i386-elf-gcc
  
CFLAGS = -m32 -c -ffreestanding -nostdlib -O2 -Wall -Wextra -g3 -O0 -fno-omit-frame-pointer
   
C_SRC_DIR = src/c/
    
C_SRCS = kernel_main.c cursor.c keyboard.c window.c utils.c printk.c gdt.c shell.c idt.c exceptions.c irq.c string_utils.c
	 
C_OBJS = $(patsubst %.c,$(OBJ_DIR)%.o,$(C_SRCS))

INC = -I./

######################
ASM_CC = nasm
	  
ASM_FLAGS = -felf32
	   
ASM_SRC_DIR = src/asm/
	    
ASM_SRCS = boot.asm load_gdt.asm load_idt.asm isr.asm reboot.asm panic.asm
		 
ASM_OBJS = $(patsubst %.asm,$(OBJ_DIR)%.o,$(ASM_SRCS))


######################
BIN = kernel.bin

LFLAGS = -m32 -T utils/linker.ld -nostdlib -nodefaultlibs

KERNEL_BIN = ./iso/boot/kernel.bin
		    
NAME = kernel.iso



all: $(NAME)

run: $(NAME)
	qemu-system-i386 -cdrom $(NAME)

debug: $(NAME)
	qemu-system-i386 -cdrom $(NAME) -s -S -no-reboot &
	gdb $(KERNEL_BIN) \
		-ex "target remote localhost:1234" \
	    -ex "set architecture i386" \
	    -ex "break $(DEBUG_BREAK)" \
	    -ex "continue"

start_build:
	docker compose up kfs_build --exit-code-from kfs_build
	make run

$(NAME): $(BIN)
	cp $(BIN) iso/boot/
	grub-mkrescue -o kernel.iso iso/
# 	docker compose up

$(BIN): $(C_OBJS) $(ASM_OBJS)
	echo "--- LINKING OBJECTS INTO BINARIES"
	$(CC) $(LFLAGS) -o $@ $(C_OBJS) $(ASM_OBJS)

$(OBJ_DIR)%.o: $(ASM_SRC_DIR)%.asm | $(OBJ_DIR)
	echo "--- ASSEMBLING $<"
	$(ASM_CC) $(ASM_FLAGS) $< -o $@

$(OBJ_DIR)%.o: $(C_SRC_DIR)%.c | $(OBJ_DIR)
	echo "--- COMPILING C CODE"
	$(CC) $(CFLAGS) $(INC) $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	@rm -rf $(ASM_OBJS) $(C_OBJS) iso/boot/$(BIN) $(BIN)
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -rf $(NAME)

re: fclean all
