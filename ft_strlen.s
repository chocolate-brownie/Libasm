default rel                            ; compute the address relative to the current address

section .text
global ft_strlen                       ; make the name visible to C

; size_t ft_strlen(char *str);
ft_strlen:
    xor rcx, rcx                       ; setup the counter = 0
.loop:
    cmp byte [rdi + rcx], 0            ; test the exit condition
    je .done                           ; leave if its true
    inc rcx                            ; otherwise increment rcx
    jmp .loop
.done:
    mov rax, rcx                       ; move rcx into rax so you can return
    ret                                ; return

section .note.GNU-stack noalloc noexec nowrite progbits
