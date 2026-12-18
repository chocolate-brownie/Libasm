SFILES = ft_strlen.s ft_strcpy.s ft_strcmp.s ft_write.s ft_read.s ft_strdup.s
OBJFILES = $(SFILES:.s=.o)
NAME = libasm.a
TEST = test_libasm

ASM = nasm -f elf64 -g -F dwarf

all: $(NAME)

$(NAME): $(OBJFILES)
	ar rcs $@ $^

%.o: %.s
	$(ASM) $< -o $@

$(TEST): main.c $(NAME)
	gcc -Wall -Wextra -Werror -g main.c $(NAME) -o $@

valgrind: $(TEST)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./$(TEST)

gdb: $(TEST)
	gdb -q -ex "layout regs" ./$(TEST)

clean:
	rm -f $(OBJFILES)

fclean: clean
	rm -f $(NAME) $(TEST)

re: fclean all

.PHONY: all clean fclean re valgrind
