; Codigo generado por PCUI (Proyecto Carley de UI)
; Para ensamblar: nasm -f elf64 output.asm -o output.o
; Para linkear: ld output.o -o output

section .text
global _start

section .data
    obj_fondo_exists db 1
    prop_fondo_tamano db "full", 0
    prop_fondo_color db "#336699", 0

_start:
    ; Salida por defecto si no hay runtime linkeado
    mov rax, 60         ; syscall: exit
    mov rdi, 0          ; error_code: 0
    syscall

; Fin del codigo
