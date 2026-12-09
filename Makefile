AS = nasm
ASFLAGS = -f elf64
CFLAGS = -Wall -Wextra -Werror
CC = gcc
NAME = libasm

all: $(NAME)

libasm: main.o lib.o
	$(CC) -o $(NAME) main.o lib.o

lib.o: lib.s
	$(AS) $(ASFLAGS) -o lib.o lib.s

main.o: main.c
	$(CC) $(CFLAGS) -c -o main.o main.c

clean:
	rm -f *.o

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
