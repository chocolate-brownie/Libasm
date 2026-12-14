section .data
msg: db 'ABCDEFGH'

section .text
global main
main:
    mov rbp, rsp    ; save the stack pointer for debugger
    
    nop
    nop

    mov eax,0FFFFFFFFh
    mov ebx,02Dh
    dec ebx
    inc eax
    
    mov rax, 60     ; code for exit syscall
    mov rdi, 0      ; return a code of zero
    syscall         ; make kernel call
    
section .bss