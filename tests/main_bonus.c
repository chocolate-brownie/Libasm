#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_list {
	void *data;
	struct s_list *next;
} t_list;

void ft_list_push_front(t_list **begin_list, void *data);
unsigned int ft_list_size(t_list *begin_list);
void ft_list_sort(t_list **begin_list, int (*cmp)(void *, void *));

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

/* -------------------------------------------------------- ft_list_sort */
static int cmp_str(void *a, void *b)
{
	return strcmp((char *)a, (char *)b);
}

static int cmp_int(void *a, void *b)
{
	return *(int *)a - *(int *)b;
}

/* builds a list in the same order as the array: {"c","a","b"} -> c -> a -> b */
static t_list *make_list(char **words, int n)
{
	t_list *list = NULL;

	while (n-- > 0)
		ft_list_push_front(&list, words[n]);
	return list;
}

/* writes the list as "a b c" into buf */
static void list_to_str(t_list *l, char *buf)
{
	buf[0] = '\0';
	while (l) {
		strcat(buf, (char *)l->data);
		if (l->next)
			strcat(buf, " ");
		l = l->next;
	}
}

static void sort_case(char **words, int n, const char *expected)
{
	t_list *list = make_list(words, n);
	char got[256];
	char label[300];

	ft_list_sort(&list, cmp_str);
	list_to_str(list, got);
	print_list(list);
	snprintf(label, sizeof(label), "expected \"%s\", got \"%s\"", expected,
		 got);
	check(strcmp(got, expected) == 0, label);
	free_list(list);
}

static void test_list_sort(void)
{
	char *mixed[] = { "c", "a", "b" };
	char *sorted[] = { "a", "b", "c" };
	char *reverse[] = { "e", "d", "c", "b", "a" };
	char *dups[] = { "b", "a", "b", "a" };
	char *one[] = { "x" };
	t_list *empty = NULL;
	int nums[] = { 42, -7, 0, 13 };
	t_list *ilist = NULL;
	int i;

	printf("\n== ft_list_sort ==\n");

	ft_list_sort(&empty, cmp_str);
	check(empty == NULL, "empty list: no crash, stays NULL");

	sort_case(one, 1, "x");
	sort_case(mixed, 3, "a b c");
	sort_case(sorted, 3, "a b c");
	sort_case(reverse, 5, "a b c d e");
	sort_case(dups, 4, "a a b b");

	/* ints: data points to an int, cmp_int compares them */
	for (i = 3; i >= 0; i--)
		ft_list_push_front(&ilist, &nums[i]);
	ft_list_sort(&ilist, cmp_int);
	check(ilist && *(int *)ilist->data == -7 &&
		      *(int *)ilist->next->data == 0 &&
		      *(int *)ilist->next->next->data == 13 &&
		      *(int *)ilist->next->next->next->data == 42,
	      "ints {42,-7,0,13} -> -7 0 13 42");
	free_list(ilist);
}

/*
void ft_list_sort(t_list **begin_list, int (*cmp)(void *, void *)) {
	t_list *node = *begin_list;
	if (node == NULL)
		return;

	int swapped = 1;
	while (swapped != 0) {
		swapped = 0;
		while (node->next != NULL) {
			if (cmp(node->data, node->next->data) > 0) {
				swap(node->data, node->next->data);
				swapped = 1;
			}
			node = node->next; // move to the next node
		}
		node = *begin_list; // reset the head so we can travel from the beginning
	}
}
*/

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
	test_list_sort();
	/* add the next test_xxx() calls here as you write the functions */

	printf("\n%s\n", g_ko ? "\033[31mSome tests failed\033[0m" :
				"\033[32mAll OK\033[0m");
	return g_ko != 0;
}
