default rel                            ; compute the address relative to the current address

section .text
global ft_strcpy                       ; make the name visible to C

; char *strcpy(char *restrict dst, const char *restrict src)
ft_strcpy:
    xor rcx, rcx                       ; setup the counter = 0
.loop:
    cmp byte [rsi + rcx], 0            ; test for the exit condition
    je .done                           ; if met jump to .done

; fallback
    mov dl, byte [rsi + rcx]           ; read from the position at source+rcx and copy it to rax
    mov byte [rdi + rcx], dl           ; write to the dest+rcx position from rax
    inc rcx                            ; increment the counter
    jmp .loop

.done:
    mov byte [rdi + rcx], 0            ; null termination
    mov rax, rdi
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
