.global main
main:
    stp x29, x30, [sp, #-16]!   // guarda la dirección de regreso
    mov x29, sp
    mov x0, #3
    mov x1, #5
    cmp x0, x1
    b.ge fin
    mov x0, x1
    b fin

fin:
    bl print_int
    mov x0, #0
    mov x1, #0
    ldp x29, x30, [sp], #16
    ret
