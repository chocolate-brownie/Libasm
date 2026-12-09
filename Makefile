AS = nasm
ASFLAGS = -f elf64
CFLAGS = -Wall -Wextra -Werror
CC = gcc
PROGRAM = libasm

all: $(PROGRAM)

libasm: main.o lib.o
	$(CC) -o $(PROGRAM) main.o lib.o

lib.o: lib.s
	$(AS) $(ASFLAGS) -o lib.o lib.s

main.o: main.c
	$(CC) $(CFLAGS) -c -o main.o main.c

clean:
	rm -r *.o

fclean: clean
	rm -f $(PROGRAM)

re: fclean all

# .PHONY: all clean fclean re