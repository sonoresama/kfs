# KFS-1

This small kernel project is the first one of the Kernel From Scratch serie. The goal is to create a simple kernel that can be booted with grub and has basic graphic interface (print characters, handle multiple windows, colors).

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
