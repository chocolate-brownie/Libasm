SFILES		= ft_strlen.s ft_strcpy.s ft_strcmp.s ft_write.s ft_read.s ft_strdup.s
OBJFILES	= ft_strlen.o ft_strcpy.o ft_strcmp.o ft_write.o ft_read.o ft_strdup.o
NAME		= libasm.a

ASM 		= nasm -f elf64 -g -F dwarf

all: $(NAME)

# libasm.a file depends on all the .o files
$(NAME): $(OBJFILES)
	ar rcs $(NAME) $^

# .o files depend on .s files
%.o: %.s
	$(ASM) $< -o $@

test: main.c $(NAME)
	gcc -Wall -Wextra -Werror main.c $(NAME) -o $@

clean: 
	rm -f $(OBJFILES)

fclean: clean 
	rm -f $(NAME) test

re: fclean $(NAME)

.PHONY: all clean fclean re
