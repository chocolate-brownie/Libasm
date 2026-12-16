#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

size_t ft_strlen(const char* s);
char* ft_strcpy(char* dst, const char* src);
int ft_strcmp(const char* s1, const char* s2);
ssize_t ft_write(int fd, const void* buf, size_t count);

static void test_strcmp(const char* s1, const char* s2) {
    int ft = ft_strcmp(s1, s2);
    int libc = strcmp(s1, s2);
    int same_sign = (ft > 0) == (libc > 0) && (ft < 0) == (libc < 0);

    printf("[%s] vs [%s] | ft: %d | libc: %d | %s\n", s1, s2, ft, libc, same_sign ? "OK" : "KO");
}

static void test_write(int fd, const void* buf, size_t count) {
    ssize_t ft, libc;
    int ft_errno, libc_errno;

    fflush(stdout);
    errno = 0;
    ft = ft_write(fd, buf, count);
    ft_errno = errno;

    fflush(stdout);
    errno = 0;
    libc = write(fd, buf, count);
    libc_errno = errno;

    printf("\nfd=%d count=%zu | ft: %zd errno=%d | libc: %zd errno=%d | %s\n", fd, count, ft,
           ft_errno, libc, libc_errno, (ft == libc && ft_errno == libc_errno) ? "OK" : "KO");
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

    test_write(1, "hello", 5);  /* normal */
    test_write(1, "", 0);       /* nothing to write */
    test_write(1, "hello", 3);  /* partial count */
    test_write(-1, "hello", 5); /* invalid fd: EBADF */
    test_write(42, "hello", 5); /* fd not open: EBADF */
    test_write(1, NULL, 5);     /* bad address: EFAULT */

    ft_write(1, msg, ft_strlen(msg));

    free(ft_dest);
    free(libc_dest);
    return (0);
}
