default rel

section .text
global ft_list_size

; unsigned int ft_list_size(t_list *begin_list);
ft_list_size:
    xor rcx, rcx                       ; setup a counter

.loop:
    cmp rdi, 0                         ; cmp whether list is 0 (exit condition)
    je .done

    inc rcx                            ; increment the counter
    mov rdi, [rdi + 8]                 ; begin_list = begin_list->next;
    jmp .loop

.done:
    mov rax, rcx
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
