section .text

KBRD_INTRFC equ 0x64
KBRD_IO     equ 0x60
KBRD_RESET  equ 0xFE

global reboot

; since it'll reboot, we don't care of the stack
reboot:
    ; clear interrupts
    cli
.loop:
    ; read the keyboard interface IO port
    in al, KBRD_INTRFC
    ; copy al into dl
    mov dl, al
    ; check if keyboard data is in buffer
    and al, 1
    ; if no data to read
    jz .loop_condition
    ; read the keyboard buffer
.read_keyboard_data:
    in al, KBRD_IO
.loop_condition:
    ; check if the 2nd bit is set
    and dl, 2
    ; if yes, go through the loop
    jne .loop
.keyboard_reset:
    ; send keyboard reset to the keyboard
    mov al, KBRD_RESET
    mov dx, KBRD_INTRFC
    out dx, al
.loop_trap:
    ; if it didnt work, do an infinite loop
    hlt
    jmp .loop_trap
    ret