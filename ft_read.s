default rel

section .text
global ft_read

extern __errno_location

; ssize_t read(int fd, void* buf, size_t count);
ft_read:
    mov rax, 0                         ; put read's syscall number in rax
    syscall                            ; make the syscall

    test rax, rax                      ; sets the flags based on rax (SF=the sign bit)
    js .negative                       ; jump if result of 'test' < 0
    ret

.negative:
    neg rax                            ; turns -value into +value cause errno wants the positive code
    push rax                           ; save the value in the stack (rsp) cause rax gonna get replaced with a new value
    call __errno_location wrt ..plt    ; ask libc: "where is errno?", and ret the value to rax. rax now holds a 64bit address; the locker at that address holds errno, a 32bit int
    pop r8                             ; get the +value from the stack

; put that value in the address we got from the __errno_location use the 32 bit part of the register
; to access 32bit and put it inside the mem address given by the rax
    mov dword [rax], r8d
    mov rax, -1                        ; the caller expects -1 error
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
