default rel

section .data
    kmh_per_ms: dd 3.6

section .text
global acceleration_asm

acceleration_asm:
    test r8, r8
    jz done
    movss xmm1, [kmh_per_ms] ; single-precision conversion constant

next_car:
    movss xmm0, [rcx + 4]    ; final velocity, km/h
    divss xmm0, xmm1         ; final velocity, m/s
    movss xmm2, [rcx]        ; initial velocity, km/h
    divss xmm2, xmm1         ; initial velocity, m/s
    subss xmm0, xmm2         ; change in velocity, m/s
    divss xmm0, [rcx + 8]    ; acceleration = change / seconds
    cvtss2si eax, xmm0       ; nearest integer, using MXCSR rounding
    mov [rdx], eax           ; one signed 32-bit integer per car

    add rcx, 12              ; next row: three 4-byte floats
    add rdx, 4               ; next output integer
    dec r8
    jnz next_car

done:
    ret