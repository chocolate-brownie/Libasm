#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

size_t ft_strlen(const char *s);
char *ft_strcpy(char *dst, const char *src);
int ft_strcmp(const char *s1, const char *s2);
ssize_t ft_write(int fd, const void *buf, size_t count);
ssize_t ft_read(int fd, void *buf, size_t count);
char *ft_strdup(const char *s);

static void test_strcmp(const char *s1, const char *s2) {
    int ft = ft_strcmp(s1, s2);
    int libc = strcmp(s1, s2);
    int same_sign = (ft > 0) == (libc > 0) && (ft < 0) == (libc < 0);

    printf("[%s] vs [%s] | ft: %d | libc: %d | %s\n", s1, s2, ft, libc, same_sign ? "OK" : "KO");
}

static void test_write(int fd, const void *buf, size_t count) {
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

static void test_read(const char *path, int bad_fd, size_t count, int null_buf) {
    char ft_buf[64] = {0};
    char libc_buf[64] = {0};
    int ft_fd = bad_fd;
    int libc_fd = bad_fd;
    ssize_t ft, libc;
    int ft_errno, libc_errno;

    if (path) {
        ft_fd = open(path, O_RDONLY);
        libc_fd = open(path, O_RDONLY);
    }

    errno = 0;
    ft = ft_read(ft_fd, null_buf ? NULL : ft_buf, count);
    ft_errno = errno;

    errno = 0;
    libc = read(libc_fd, null_buf ? NULL : libc_buf, count);
    libc_errno = errno;

    printf("%s count=%zu | ft: %zd errno=%d [%s] | libc: %zd errno=%d [%s] | %s\n",
           path ? path : "bad fd", count, ft, ft_errno, ft_buf, libc, libc_errno, libc_buf,
           (ft == libc && ft_errno == libc_errno && memcmp(ft_buf, libc_buf, sizeof(ft_buf)) == 0)
               ? "OK"
               : "KO");

    if (path) {
        close(ft_fd);
        close(libc_fd);
    }
}

int main(void) {
    const char *msg;
    size_t size;
    char *ft_dest;
    char *libc_dest;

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

    FILE *f = fopen("read_test.txt", "w");

    fputs("Hello, World!", f);
    fclose(f);

    test_read("read_test.txt", 0, 5, 0);  /* read part of the file */
    test_read("read_test.txt", 0, 13, 0); /* read the whole file */
    test_read("read_test.txt", 0, 50, 0); /* ask for more than exists */
    test_read("read_test.txt", 0, 0, 0);  /* read nothing */
    test_read(NULL, -1, 5, 0);            /* invalid fd: EBADF */
    test_read(NULL, 42, 5, 0);            /* fd not open: EBADF */
    test_read("read_test.txt", 0, 5, 1);  /* NULL buffer: EFAULT */

    remove("read_test.txt");

    ft_write(1, msg, ft_strlen(msg));

    printf("\n\n\nTesting strdup...\n");
    char *newdup = ft_strdup("Hello, World!\n");
    printf("%s", newdup);

    free(newdup);
    free(ft_dest);
    free(libc_dest);
    return (0);
}
