NAME = libasm.a

# ---------------------------------------------------------------- sources
SRC_DIR = src
OBJ_DIR = obj
TEST_DIR = tests

SRC = ft_strlen.s ft_strcpy.s ft_strcmp.s ft_write.s ft_read.s ft_strdup.s

SRC_BONUS = ft_list_push_front.s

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
TEST_BONUS = test_libasm_bonus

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
	rm -f $(NAME) $(TEST) $(MALLOC_FAIL) $(TEST_BONUS)

re: fclean all

# ================================================================ tests
$(TEST): $(TEST_DIR)/main.c $(NAME)
	$(CC) $(CFLAGS) $< $(NAME) -o $@

$(MALLOC_FAIL): $(TEST_DIR)/malloc_fail.c $(NAME)
	$(CC) $(CFLAGS) $< $(NAME) -o $@

# bonus tests link against the bonus version of libasm.a.
# --whole-archive: main_bonus.c skips functions that are not written yet,
# and this makes the linker include every function that IS in libasm.a.
$(TEST_BONUS): $(TEST_DIR)/main_bonus.c $(OBJ_DIR)/.bonus
	$(CC) $(CFLAGS) $< -Wl,--whole-archive $(NAME) -Wl,--no-whole-archive -o $@

test: $(TEST)
	./$(TEST)

valgrind: $(TEST)
	$(VALGRIND) ./$(TEST)

test_null: $(TEST)
	./$(TEST) null

malloc_fail: $(MALLOC_FAIL)
	./$(MALLOC_FAIL)

test_bonus: $(TEST_BONUS)
	./$(TEST_BONUS)

# nouserintercepts: lets main_bonus.c's own malloc (the "malloc fails" test) work under valgrind
valgrind_bonus: $(TEST_BONUS)
	$(VALGRIND) --soname-synonyms=somalloc=nouserintercepts ./$(TEST_BONUS)

gdb: $(TEST)
	gdb -q -ex "layout regs" ./$(TEST_BONUS)

.PHONY: all bonus clean fclean re test valgrind test_null malloc_fail \
	test_bonus valgrind_bonus gdb
