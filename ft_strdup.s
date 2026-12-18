default rel                            ; makes label addresses PIE-safe

section .text
global ft_strdup

extern ft_strlen
extern ft_strcpy
extern malloc

ft_strdup:
    push rdi                           ; holding the original value inside the stack

; takes the s1 and calculate its lenght, s1 is already inside rdi
; return goes inside rax
    call ft_strlen

; call malloc, s1_len is inside rax now, I have to put it inside rdi so malloc can use it
    mov rdi, rax
    inc rdi                            ; increment the value by 1byte for the malloc(len+1)
    call malloc wrt ..plt              ; now malloc's return is inside rax again

; did malloc failed?
    test rax, rax                      ; sets the flags based on rax (ZF)
    jz .fail                           ; jump if result was zero (NULL)

; inside rax I have the address to the allocated memory
; now I have to copy the original s1 into the newly allocated mem location
; organize the values to rdi(1arg)=dest rsi(2arg)=src so strcpy can use them
    mov rdi, rax
    mov rsi, [rsp]

    call ft_strcpy                     ; Boom!
    pop rdi                            ; on every path that reaches a ret, the stack must be back to how it was when you entered
    ret                                ; rax now hold the newly creation of char *s1

.fail:                                 ; on fail return NULL
    pop rdi                            ; on every path that reaches a ret, the stack must be back to how it was when you entered
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
