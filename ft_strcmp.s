default rel

section .text
global ft_strcmp

ft_strcmp:
    xor rdx, rdx                       ; counter1 for s1
    xor rcx, rcx                       ; counter2 for s2

.loop:
    mov r8b, byte [rdi + rdx]          ; use the counter1 to read s1's bytes into dil
    mov r9b, byte [rsi + rcx]          ; use the counter2 to read s2's bytes into sil

    cmp r8b, r9b                       ; comapre the values in the registers are the same?
    jne .done                          ; if not equal, we've found diff jump

    cmp r8b, 0
    je .done

    inc rcx                            ; otherwise counter1++
    inc rdx                            ; otherwise counter2++

    jmp .loop

.done:
    movzx rsi, r8b                     ; copy the 8bit value into a big reg
    movzx rdi, r9b

    sub rsi, rdi                       ; find the diff
    mov rax, rsi                       ; move to rax so we can return
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
