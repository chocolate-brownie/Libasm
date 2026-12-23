default rel

section .text
global ft_list_push_front

extern malloc

; void ft_list_push_front(t_list **begin_list, void *data);
ft_list_push_front:
; rdi is a locker that holds an address to another locker where the beginning of the list exist
; we have to save rdi (&head) rsi (*data) and it cause malloc will replace it
; push them both to the stack
    push rdi                           ; pushed the address of the current head to the stack
    push rsi                           ; pused the address of the *data to the stack

; call malloc to get 16 bytes of mem (space of a newnode)

    sub rsp, 8                         ; fix the stack
    mov rdi, 16
    call malloc wrt ..plt              ; now malloc's return is inside rax again
    add rsp, 8                         ; give back the 8bytes to the stack

; did malloc failed?
    test rax, rax                      ; sets the flags based on rax (ZF)
    jz .fail                           ; jump if result was zero (NULL)

; now in rax we have the address of the new node
; take back the rsi holding *data
    pop rsi
    mov [rax], rsi                     ; newnode->data = data

    pop rdi
    mov r8, [rdi]
    mov [rax + 8], r8                  ; newnode->next = *begin_list

; update the head
    mov [rdi], rax                     ; *begin_list = newnode
    ret

.fail:
    pop rsi
    pop rdi
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
