.global main
main:
    stp x29, x30, [sp, #-32]!
    mov x29, sp
    stp x19, x20, [sp, #16]
    mov x20, #10
    mov x19, #1
    b bucle
bucle:
    add x0, x19, #1
    mov x19, x0
    bl print_int
    cmp x19, x20
    b.lt bucle
    mov x0, #0
    mov x1, #0
    ldp x19, x20, [sp, #16]
    ldp x29, x30, [sp], #32
    ret
