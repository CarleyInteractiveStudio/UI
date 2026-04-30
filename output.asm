; Codigo generado por PCUI (Proyecto Carley de UI)
section .text
global _start

section .data
    obj_fondo_exists db 1
    prop_fondo_tamano db "full", 0
    prop_fondo_color db "#336699", 0

_start:
    ; Aqui es donde el runtime de PCUI tomaria el control
    ; Por ahora, solo hacemos un exit exitoso en x86_64 Linux
    mov rax, 60         ; syscall: exit
    mov rdi, 0          ; error_code: 0
    syscall

; Fin del codigo
