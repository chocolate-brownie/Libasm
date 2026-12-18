default rel                            ; compute the address relative to the current address

section .text
global ft_strcmp

; int ft_strcmp(const char *s1, const char *s2);
ft_strcmp:
    xor rcx, rcx                       ; counter=0

.loop:
    mov r8b, byte [rdi + rcx]          ; use the counter1 to read s1's bytes into r8b
    mov r9b, byte [rsi + rcx]          ; use the counter1 to read s2's bytes into r9b

    cmp r8b, r9b                       ; compare the values in the registers are the same?
    jne .done                          ; if not equal, we've found diff jump

    cmp r8b, 0
    je .done

    inc rcx                            ; otherwise counter1++

    jmp .loop

.done:
    movzx rsi, r8b                     ; copy the 8bit value into a big reg
    movzx rdi, r9b

    sub rsi, rdi                       ; find the diff
    mov rax, rsi                       ; move to rax so we can return
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
