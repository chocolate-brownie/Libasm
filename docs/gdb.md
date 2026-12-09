# gdb cheat sheet (assembly)

## Build for debugging

```sh
nasm -f elf64 -g -F dwarf prog.asm -o prog.o   # -g -F dwarf = source lines in gdb
ld prog.o -o prog
gdb -q ./prog                                  # -q = no banner
gdb -q -x prog.gdb ./prog                      # also run the commands in prog.gdb
```

## Start, stop, restart

| Command | What it does |
|---|---|
| `starti` | start and stop at the very first instruction |
| `run` / `r` | run (asks to restart if already running) |
| `continue` / `c` | run until the next breakpoint |
| `kill` | stop the program |
| `quit` / `q` | exit gdb |
| *Enter* | repeat the last command |

## Breakpoints

| Command | What it does |
|---|---|
| `break _start` | stop at a label |
| `break _start.loop` | stop at a local label (`.loop` inside `_start`) |
| `break 16` | stop at line 16 of the current file |
| `break ft_strlen` | stop at a function (also works from a C program) |
| `info breakpoints` | list them |
| `delete 2` | remove breakpoint 2 (`delete` alone removes all) |
| `disable 2` / `enable 2` | turn one off / on |
| `break 16 if $rcx == 0` | stop only when the condition is true |

## Stepping

| Command | What it does |
|---|---|
| `si` | run one instruction (goes into `call`) |
| `ni` | run one instruction (runs a whole `call` without going inside) |
| `si 4` | run 4 instructions |
| `finish` | run until the current function returns |

`step` / `next` work on source lines; in assembly, `si` / `ni` are more predictable.

## Look at registers (the value *in* the register)

| Command | Shows |
|---|---|
| `p $rax` | decimal |
| `p/x $rax` | hex |
| `p/t $rax` | binary |
| `p/c $al` | as a character |
| `p $cl` | sub-registers work too: `eax`, `ax`, `al`, `cl` … |
| `info registers` | all general registers |
| `info registers rax rcx` | just these |
| `p $rip` | address of the next instruction |
| `p $eflags` | flags (`ZF` set = last result was zero) |

## Look at memory (the value *at* an address)

`x/<count><format><size> <address>`

| Format | Size |
|---|---|
| `x` hex, `d` decimal, `t` binary, `c` char, `s` string, `i` instruction | `b` 1 byte, `h` 2, `w` 4, `g` 8 |

| Command | Shows |
|---|---|
| `x/gx $rsp` | 8 bytes at the top of the stack |
| `x/4gx $rsp` | top 4 stack values |
| `x/c $rsi` | 1 character at the address in `rsi` |
| `x/s $rdi` | the string at the address in `rdi` |
| `x/16c &codes` | 16 characters starting at label `codes` |
| `x/8xb $rsi` | 8 bytes, one by one, in hex |
| `x/5i $rip` | the next 5 instructions |

`x` follows the value as an address. If it says `Cannot access memory`, the register holds a number, not an address: use `p` instead.

## Show values automatically after every step

| Command | What it does |
|---|---|
| `display/x $rax` | print `rax` in hex after each step |
| `display $rcx` | print `rcx` in decimal after each step |
| `display/i $pc` | print the next instruction after each step |
| `info display` | list them |
| `undisplay 1` | remove display 1 |

## Stop when something changes

| Command | What it does |
|---|---|
| `watch $rax` | stop whenever `rax` changes (slow: steps one instruction at a time) |
| `watch *(long *)0x401000` | stop when 8 bytes at that address change |
| `rwatch` / `awatch` | stop on read / on read or write |

## Change things while running

| Command | What it does |
|---|---|
| `set $rax = 42` | change a register |
| `set *(char *)$rsi = 'X'` | change a byte in memory |
| `jump 14` | continue from line 14 (careful: skips code) |

## Where am I?

| Command | Shows |
|---|---|
| `list` | source around the current line |
| `frame` | current location |
| `backtrace` / `bt` | call chain (useful when a C program calls your function) |
| `x/c $rsi` | also shows the nearest label, e.g. `0x401001 <codes+1>: 49 '1'` |
| `info proc mappings` | memory layout: code, data, stack, with permissions |

## TUI (text windows)

| Command | What it does |
|---|---|
| `layout src` | source window |
| `layout asm` | disassembly window |
| `layout regs` | registers window (changed ones are highlighted) |
| `tui disable` | back to the plain prompt |
| `focus cmd` | arrow keys go to the command history, not the source window |
| `Ctrl+L` | redraw the screen if output garbles it |
| `Ctrl+X a` | toggle TUI on / off |

Source and registers side by side:

```
tui new-layout split {-horizontal src 1 regs 1} 2 status 0 cmd 1
layout split
```

## Rebuild without leaving gdb

```
shell nasm -f elf64 -g -F dwarf prog.asm -o prog.o && ld prog.o -o prog
run
```

`run` reloads the changed program and keeps your breakpoints and displays.

## Startup file (prog.gdb)

```
tui new-layout split {-horizontal src 1 regs 1} 2 status 0 cmd 1
layout split
break _start.loop
display/x $rax
display $rcx
display/x $rsp
run
```

Start with `gdb -q -x prog.gdb ./prog`. Don't forget the `-x`: without it, gdb tries to load the `.gdb` file as the program.
