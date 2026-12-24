#include <stdio.h>
#include <stdlib.h>

typedef struct s_list {
	void *data;
	struct s_list *next;
} t_list;

void ft_list_push_front(t_list **begin_list, void *data);
unsigned int ft_list_size(t_list *begin_list);

static int g_ko;

static void check(int ok, const char *what)
{
	printf("  %s  %s\n", ok ? "\033[32mOK\033[0m" : "\033[31mKO\033[0m",
	       what);
	if (!ok)
		g_ko++;
}

/* prints: [c] -> [b] -> [a] -> NULL */
static void print_list(t_list *l)
{
	printf("  list: ");
	while (l) {
		printf("[%s] -> ", (char *)l->data);
		l = l->next;
	}
	printf("NULL\n");
}

static void free_list(t_list *l)
{
	t_list *next;

	while (l) {
		next = l->next;
		free(l);
		l = next;
	}
}

/* -------------------------------------------------------- ft_list_size */
static void test_list_size(void)
{
	t_list *list = NULL;
	char x[] = "x";
	int i;

	printf("\n== ft_list_size ==\n");

	check(ft_list_size(NULL) == 0, "empty list (NULL) -> 0");

	ft_list_push_front(&list, x);
	check(ft_list_size(list) == 1, "1 node -> 1");

	for (i = 0; i < 4; i++)
		ft_list_push_front(&list, x);
	check(ft_list_size(list) == 5, "5 nodes -> 5");

	check(ft_list_size(list->next) == 4, "start from 2nd node -> 4");

	free_list(list);
}

/* ---------------------------------------------------- ft_list_push_front */
static void test_push_front(void)
{
	t_list *list = NULL;
	t_list *old_head;
	char a[] = "a", b[] = "b", c[] = "c";

	printf("\n== ft_list_push_front ==\n");

	ft_list_push_front(&list, a);
	print_list(list);
	check(list != NULL, "head is no longer NULL");
	check(list && list->data == a, "data is the pointer we passed");
	check(list && list->next == NULL, "next of the only node is NULL");

	old_head = list;
	ft_list_push_front(&list, b);
	print_list(list);
	check(list != old_head, "head moved to the new node");
	check(list && list->data == b, "new first node holds b");
	check(list && list->next == old_head, "new node's next = old head");

	ft_list_push_front(&list, c);
	print_list(list);
	check(list && list->data == c && list->next && list->next->data == b &&
		      list->next->next && list->next->next->data == a,
	      "order is c -> b -> a");

	printf("size: %d", ft_list_size(list));

	free_list(list);
}

int main(void)
{
	test_push_front();
	test_list_size();
	/* add the next test_xxx() calls here as you write the functions */

	printf("\n%s\n", g_ko ? "\033[31mSome tests failed\033[0m" :
				"\033[32mAll OK\033[0m");
	return g_ko != 0;
}
