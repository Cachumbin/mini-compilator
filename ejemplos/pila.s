.global main
main:
    stp x29, x30, [sp, #-16]!
    mov x29, sp
    mov x0, #10
    str x0, [sp, #-16]!
    mov x0, #20
    str x0, [sp, #-16]!
    mov x0, #30
    str x0, [sp, #-16]!
    mov x0, #0
    ldr x0, [sp], #16
    ldr x1, [sp], #16
    add x0, x0, x1
    ldr x1, [sp], #16
    add x0, x0, x1
    bl print_int
    mov x0, #0
    ldp x29, x30, [sp], #16
    ret

