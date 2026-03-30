# KFS-2

This small kernel project is the second one of the Kernel From Scratch serie. The goal is to create a simple kernel that can be booted with grub and has basic graphic interface (print characters, handle multiple windows, colors). Also, it should now have a GDT with the kernel code, stack and data space, and user code, stack and data space in different segment. Since we're using flat model, the managment is pretty easy. It also include an IDT to avoid pulling keyboard events, and with some basic IRQs to handle errors. Finally, we develop a micro shell with some little interaction.

## Prerequisite

To build the kernel you need:

* Docker
* Make
* A C cross-compiler for i386 (elf format)
* QEMU
Docker is used to build an iso with grub that will be used to boot the kernel.
Make is used to compile the code and run the docker compose.
I built a gcc cross compiler for my system using the [OSDev tutorial](https://wiki.osdev.org/GCC_Cross-Compiler) but you are free to use any cross compiler that suits you or even gcc with appropriate flags. By default, Make will look for the cross-compiler in */home/user/opt/cross/bin*.

## How to use

If you have all the prerequisite installed, you can just run ```make``` to build and run the kernel in Qemu.
The interface is based on **VIM**. Therefore, by default you enter in **insert mode**. In this mode you can type anything and move from right to left using the LEFT and RIGHT arrows. When you press ESC, you enter **normal mode*. In this mode, you can navigate through left to right using h and l, and you can scroll up and down using k and j. Typing i will put you back in insert mode.

Max 79 characters per line since it's for the moment useless to write a command that is longer than a line (don't worry, it'll be quickly changed).

## Shell commands and feature

- You can use caps lock and shift
- You can use arrows up and down to go to the start / end of the text in edit mode, or browse the command history
- In term of commands, you can use the following:
	- `help`:           This little thing
	- `halt`:           Send hlt instruction to the CPU
	- `reboot`:         Reboot the computer
	- `clear`:          Clear the current window
	- `history [-c]`:   Display or clear the shell history
	- `div0`:           Try to make a division by 0 (IDT)
	- `stack <n>`:      Display `n` elements in the stack.
	- `window <n>`:     Change to window `n` (between 1 and 3)
	- `echo [...args]`: Print each `args` separated by one space with new line at the end
	- `panic`:          Simulate kernel panic
