NAME = libasm.a

# ---------------------------------------------------------------- sources
SRC_DIR = src
OBJ_DIR = obj
TEST_DIR = tests

SRC = ft_strlen.s ft_strcpy.s ft_strcmp.s \
              ft_write.s ft_read.s ft_strdup.s

SRC_BONUS = ft_atoi_base_bonus.s ft_list_push_front_bonus.s \
              ft_list_size_bonus.s ft_list_sort_bonus.s \
              ft_list_remove_if_bonus.s

OBJ         = $(addprefix $(OBJ_DIR)/mandatory/, $(SRC:.s=.o))
OBJ_BONUS   = $(addprefix $(OBJ_DIR)/bonus/, $(SRC_BONUS:.s=.o))

# ---------------------------------------------------------------- tools
ASM = nasm
ASMFLAGS = -f elf64 -g -F dwarf
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
VALGRIND = valgrind --leak-check=full --show-leak-kinds=all \
              --track-origins=yes --error-exitcode=1

# ---------------------------------------------------------------- tests
TEST = test_libasm
MALLOC_FAIL = test_malloc_fail

# ================================================================ rules
all: $(NAME)

$(NAME): $(OBJ)
	ar rcs $@ $^

# bonus = mandatory + bonus objects in the same libasm.a.
# The .bonus marker file makes a second 'make bonus' do nothing.
bonus: $(OBJ_DIR)/.bonus

$(OBJ_DIR)/.bonus: $(OBJ) $(OBJ_BONUS)
	ar rcs $(NAME) $^
	touch $@

# one pattern rule per folder: src/X/name.s -> obj/X/name.o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.s
	@mkdir -p $(dir $@)
	$(ASM) $(ASMFLAGS) $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME) $(TEST) $(MALLOC_FAIL)

re: fclean all

# ================================================================ tests
$(TEST): $(TEST_DIR)/main.c $(NAME)
	$(CC) $(CFLAGS) $< $(NAME) -o $@

$(MALLOC_FAIL): $(TEST_DIR)/malloc_fail.c $(NAME)
	$(CC) $(CFLAGS) $< $(NAME) -o $@

test: $(TEST)
	./$(TEST)

valgrind: $(TEST)
	$(VALGRIND) ./$(TEST)

test_null: $(TEST)
	./$(TEST) null

malloc_fail: $(MALLOC_FAIL)
	./$(MALLOC_FAIL)

gdb: $(TEST)
	gdb -q -ex "layout regs" ./$(TEST)

.PHONY: all bonus clean fclean re test valgrind test_null malloc_fail gdb
