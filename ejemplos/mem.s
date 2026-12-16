.global _start
.text
_start:
    mov  x0, #0
    mov x1, #4096
    mov x2, #3
    mov x3, 0x22
    mov x4, #-1
    mov x5, #0


    mov x8, #222
    svc #0

    mov x9, x0

    mov w1, #66
    strb w1, [x9]
    mov w1, #111
    strb w1, [x9, #1]
    strb w1, [x9, #2]
    mov w1, #108
    strb w1, [x9, #3]

    ldrb w2, [x9, #0]
    strb w2, [x9, #16]

    ldrb w2, [x9, #1]
    strb w2, [x9, #17]

    ldrb w2, [x9, #2]
    strb w2, [x9, #18]

    ldrb w2, [x9, #3]
    strb w2, [x9, #19]
    
    mov w2, #10
    strb w2, [x9, #20]

    add x1, x9, #16

    mov x0, #1
    mov x2, #5
    mov x8, #64
    svc #0

    mov x0, x9
    mov x1, #4096
    mov x8, #215
    svc #0

    mov x0, #0
    mov x8, #93
    svc #0
