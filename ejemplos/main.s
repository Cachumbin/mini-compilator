.global main
main:
    stp x29, x30, [sp, #-16]!   // guarda la dirección de regreso
    mov x29, sp
    mov x0, #100
    mov x1, #4
    sub x0, x0, x1
    mov x1, #3
    sdiv x0, x0, x1
    bl  print_int               // imprime lo que hay en x0
    mov x0, #0                  // código de salida: todo bien
    ldp x29, x30, [sp], #16     // recupera la dirección de regreso
    ret
    