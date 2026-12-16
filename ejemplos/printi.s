.global _start
.text
_start:
    mov  x0, #1               // 1 = pantalla
    adrp x1, msg              // dirección del texto
    add  x1, x1, :lo12:msg
    mov  x2, #12              // largo: h o l a ! \n
    mov  x8, #64              // write

    svc  #0
    
    mov  x0, #7               // código de salida
    mov  x8, #93              // exit
    svc  #0

.section .rodata
msg: .ascii "hola mundo!\n"
