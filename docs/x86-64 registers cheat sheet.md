# x86-64 registers cheat sheet

Registers marked **Yes** are free to use. Registers marked **Only if you push/pop it** are usable
too, but you must `push` them at the start and `pop` them before `ret`, because the code that
called you expects them unchanged.

## All registers

Each row is ONE register. The 32, 16 and 8-bit names are just its smaller parts.

| 64-bit | 32-bit | 16-bit | 8-bit | Free to use? | Use it for |
|---|---|---|---|---|---|
| rdi | edi | di | dil | Yes | 1st argument |
| rsi | esi | si | sil | Yes | 2nd argument |
| rdx | edx | dx | dl | Yes | 3rd argument, or a temporary value |
| rcx | ecx | cx | cl | Yes | Counter / index |
| rax | eax | ax | al | Yes | Return value |
| r8 | r8d | r8w | r8b | Yes | Temporary value |
| r9 | r9d | r9w | r9b | Yes | Temporary value |
| r10 | r10d | r10w | r10b | Yes | Temporary value |
| r11 | r11d | r11w | r11b | Yes | Temporary value |
| rbx | ebx | bx | bl | Only if you push/pop it | Holding your value across a call (the function you call won't touch it). Not needed if you saved your value on the stack instead |
| r12 | r12d | r12w | r12b | Only if you push/pop it | Same as rbx |
| r13 | r13d | r13w | r13b | Only if you push/pop it | Same as rbx |
| r14 | r14d | r14w | r14b | Only if you push/pop it | Same as rbx |
| r15 | r15d | r15w | r15b | Only if you push/pop it | Same as rbx |
| rbp | ebp | bp | bpl | No | Leave it alone |
| rsp | esp | sp | spl | Never | The stack. Never use it for data |

## Which part to use

Pick the part that matches the size of your data.

| Part | Size | Holds | Use it for (libasm examples) |
|---|---|---|---|
| 64-bit (rax, rdi, r8…) | 8 bytes | Addresses, `size_t`, `ssize_t`, `long` | String addresses, strlen's result, byte counts for write/read |
| 32-bit (eax, edi, r8d…) | 4 bytes | `int`, `unsigned int` | strcmp's result, a file descriptor (fd) |
| 16-bit (ax, di, r8w…) | 2 bytes | `short` | Almost never. You won't need it in libasm |
| 8-bit (al, dil, r8b…) | 1 byte | `char`, `unsigned char` | One character of a string |

## Conditional jumps

Each jump reads one flag set by the instruction before it (`cmp` or `test`).

| Jump | Reads flag | Jumps when | Typical use |
|---|---|---|---|
| `je` | ZF = 1 | result was zero | after `cmp a, b`: a == b |
| `jz` | ZF = 1 | result was zero | after `test rax, rax`: rax == 0 (e.g. malloc returned NULL) |
| `jne` / `jnz` | ZF = 0 | result was not zero | not equal / not zero |
| `js` | SF = 1 | result was negative (top bit 1) | after `test rax, rax`: rax < 0 (e.g. syscall error) |
| `jg` | ZF = 0 and SF = OF | a > b (signed) | after `cmp a, b`; or after `test eax, eax`: eax > 0 (e.g. cmp's result says "swap" in ft_list_sort) |
| `jle` | ZF = 1 or SF ≠ OF | a <= b (signed) | the opposite of `jg`: after `test eax, eax`: eax <= 0 |

`je` and `jz` are the same instruction (same bytes). `cmp a, b` computes a - b, which is zero
exactly when a equals b. Source: Duntemann ch. 9, "A Jungle of Jump Instructions".

`jg` and `jle` treat the numbers as **signed**, so -1 counts as less than 2. For **unsigned**
numbers (sizes, addresses) use `ja` (above) and `jbe` (below or equal) instead: they treat -1 as
`0xffff...`, the biggest number. OF is the overflow flag; checking SF = OF is what makes the
comparison still right when `a - b` overflows.

**3 rules**

1. Writing a 32-bit part (eax) sets the top half of rax to 0. Writing an 8 or 16-bit part (al, ax)
   leaves the rest unchanged. Don't write to a small part (dil, sil) while the big register
   (rdi, rsi) still holds an address you need.
2. To load a byte for math, use `movzx eax, byte [rdi]`, not `mov al, [rdi]`.
3. After a `call` or `syscall`, every **Yes** register may have changed.

Source: Duntemann ch. 12, section "Callers, Callees, and Clobbers" (checked).

## Debugging with VSCodium

Pick a setup in **Run and Debug** (Ctrl+Shift+D), set a breakpoint (red dot), press **F5**. Every
setup runs `make` first. Without a breakpoint the program just runs to the end.

### Keys

| Key | Does |
|---|---|
| F5 | Start / continue to the next breakpoint |
| F10 | Step over: one line, runs a whole `call` |
| F11 | Step in: from a C call into your `.s` file |
| Shift+F11 | Step out: back to the C code |
| Shift+F5 | Stop |

### See registers

**Variables → Registers → General Purpose Registers.** Values are in hex: `0x40` = 64.

Watch panel (+), one register in decimal / hex / binary: `$rcx,d` `$rax,x` `$rax,b`

### See the stack (not the call stack)

**Watch panel**, top 8 values, `[0]` = top of the stack:

```
*(unsigned long(*)[8])$rsp,x
```

The setups use `"expressions": "native"`. Without it, put `/nat ` in front, or you get a syntax
error.

**Debug Console** (Ctrl+Shift+Y):

```
memory read -fx -s8 -c8 $rsp
```

The setups also print this automatically on every pause, through a stop hook in
`.vscode/launch.json`:

```json
"initCommands": ["target stop-hook add -o 'memory read -fx -s8 -c8 $rsp'"]
```

### Other Debug Console commands

| Command | Shows |
|---|---|
| `register read rax rcx` | just these registers |
| `x/s $rdi` | the string `rdi` points to |
| `x/c $rsi` | one character at `rsi` |

If the console treats a command as an expression, start it with a backtick: `` `memory read ... ``

### If it shows disassembly instead of your .s file

The source path in the debug info is wrong. The Makefile passes `$(abspath $<)` to `nasm` to fix
that. Stop and press F5 again to rebuild.
