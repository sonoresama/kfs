ASM_CC = nasm

ASM_FLAGS = -felf32

ASM_SRC = boot.asm

ASM_OBJ = boot.o


CC = /home/eorer/opt/cross/bin/i386-elf-gcc
#CC = /home/tito/opt/cross/bin/i386-elf-gcc

CFLAGS = -c -ffreestanding -nostdlib -O2 -Wall -Wextra -g3 -O0 -fno-omit-frame-pointer

SRC_DIR = src/

SRCS = kernel_main.c cursor.c keyboard.c window.c utils.c printk.c gdt.c shell.c

INC = -I./

OBJ_DIR = obj/

OBJS = $(SRCS:%.c=$(OBJ_DIR)%.o)

BIN = kernel.bin

LFLAGS = -T utils/linker.ld -nostdlib -nodefaultlibs

KERNEL_BIN = ./iso/boot/kernel.bin

NAME = kernel.iso



all: run

run: $(NAME)
	qemu-system-i386 -cdrom $(NAME) -no-reboot 

debug: $(NAME)
	qemu-system-i386 -cdrom $(NAME) -s -S -no-reboot &
	gdb $(KERNEL_BIN) \
		-ex "target remote localhost:1234" \
	    -ex "set architecture i386" \
	    -ex "break load_gdt" \
	    -ex "continue"

$(NAME): $(BIN)
	mv $(BIN) iso/boot/
	docker compose up

$(BIN): $(OBJS) $(ASM_OBJ)
	echo "--- LINKING OBJECTS INTO BINARIES"
	$(CC) $(LFLAGS) -o $@ $(OBJS) $(ASM_OBJ)

$(ASM_OBJ): $(ASM_SRC)
	echo "--- ASSEMBLING ASM CODE"
	$(ASM_CC) $(ASM_FLAGS) $(ASM_SRC) -o $@

$(OBJ_DIR)%.o: $(SRC_DIR)%.c 
	echo "--- COMPILING C CODE"
	mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INC) $< -o $@

clean:
	@rm -rf $(ASM_OBJ) $(OBJS) iso/boot/$(BIN)
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -rf $(NAME)

re: fclean all
