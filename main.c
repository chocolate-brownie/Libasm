#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t ft_strlen(const char* s);
char* ft_strcpy(char* dst, const char* src);
int ft_strcmp(const char* s1, const char* s2);

static void test_strcmp(const char* s1, const char* s2) {
    int ft = ft_strcmp(s1, s2);
    int libc = strcmp(s1, s2);
    int same_sign = (ft > 0) == (libc > 0) && (ft < 0) == (libc < 0);

    printf("[%s] vs [%s] | ft: %d | libc: %d | %s\n", s1, s2, ft, libc, same_sign ? "OK" : "KO");
}

int main(void) {
    const char* msg;
    size_t size;
    char* ft_dest;
    char* libc_dest;

    msg = "Hello, World!";

    printf("ft: %zu | libc: %zu\n", ft_strlen(msg), strlen(msg));

    size = ft_strlen(msg) + 1;
    ft_dest = malloc(size + 10);
    libc_dest = malloc(size + 10);

    if (!ft_dest || !libc_dest)
        return (free(ft_dest), free(libc_dest), 1);

    memset(ft_dest, 'X', size + 9);
    ft_dest[size + 9] = '\0';
    memset(libc_dest, 'X', size + 9);
    libc_dest[size + 9] = '\0';

    printf("ft: [%s] | libc: [%s]\n", ft_strcpy(ft_dest, msg), strcpy(libc_dest, msg));

    test_strcmp("abc", "abc");
    test_strcmp("abc", "ab");
    test_strcmp("ab", "abc");
    test_strcmp("", "");
    test_strcmp("", "abc");
    test_strcmp("abc", "");
    test_strcmp("abd", "abc");
    test_strcmp("x", "y");
    test_strcmp("\xff", "a");
    test_strcmp("a", "\xff");

    free(ft_dest);
    free(libc_dest);
    return (0);
}
