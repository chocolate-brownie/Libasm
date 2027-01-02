default rel

section .text
global ft_list_sort

; void ft_list_sort(t_list **begin_list, int (*cmp)(void *, void *));
ft_list_sort:
    push rbx
    push r12
    push r13
    push r14
    push r15

    mov rbx, [rdi]                     ; rbx = node (for the traveling)
    mov r14, [rdi]                     ; r14 = node (first node save)
    mov r15, rsi                       ; r15 = cmp()

    test rbx, rbx                      ; check whether rbx is 0 and sets the flags
    jz .done                           ; jump if its 0

    mov r12, 1                         ; create a bool `swapped = 1`

.loop1:
    test r12, r12                      ; loop1 exit condition, check whether swap is 0
    jz .done

    xor r12, r12                       ; swapped = 0
    mov rbx, r14                       ; reset the head

.loop2:
; loop2 exit condition
    mov rax, [rbx + 8]                 ; rax = node->next
    test rax, rax                      ; check rax against itself for the NULL
    jz .loop1                          ; yes -> rbx is the last node -> leave the loop2

; run the cmp function, setup the rdi and rsi for it

    mov rdi, [rbx]                     ; rdi=node->data (1st arg)

    mov r13, [rbx + 8]                 ; r13 = node->next
    mov rsi, [r13]                     ; rsi = node->next->data

    call r15
    cmp eax, 0                         ; check the condition > 0
    jle .no_swap                       ; already in order -> skip swap -> move to the next node

; swap and sets the flags here, setup rdi and rsi first for the swap function

    mov rdi, rbx                       ; rdi=node->data (1st arg)

    mov r13, [rbx + 8]                 ; r13 = node->next
    mov rsi, r13                       ; rsi = node->next->data

    call ft_swap
    mov r12, 1                         ; swap = 1

.no_swap:
    mov rbx, [rbx + 8]                 ; move to the next node node=node->next
    jmp .loop2

.done:
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx

    ret

;;;;;;;;;;;;;;;;;;;;; Helper function ;;;;;;;;;;;;;;;;;
; void ft_swap(void **, void **);
ft_swap:
    mov r8, [rdi]

    mov r9, [rsi]
    mov [rdi], r9

    mov [rsi], r8
    ret
