/*
 * libasm test suite
 *
 *   ./test_libasm          safe tests (valgrind-clean)
 *   ./test_libasm null     also passes NULL buffers to write/read (EFAULT)
 *                          valgrind reports these on purpose, for ft AND libc
 *
 * Exit code: 0 if every test is OK, 1 otherwise.
 */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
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

#define GREEN "\033[32m"
#define RED "\033[31m"
#define BOLD "\033[1m"
#define RESET "\033[0m"

static int g_ok;
static int g_ko;

/* print one result line and count it */
__attribute__((format(printf, 2, 3)))
static void result(int ok, const char *fmt, ...) {
    va_list ap;

    if (ok)
        g_ok++;
    else
        g_ko++;
    printf("  %s%s%s  ", ok ? GREEN : RED, ok ? "OK" : "KO", RESET);
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("\n");
}

static void title(const char *name) {
    printf("\n" BOLD "=== %s ===" RESET "\n", name);
}

static int sign(int x) {
    return (x > 0) - (x < 0);
}

/* ---------------------------------------------------------------- strlen */

static void test_strlen(const char *label, const char *s) {
    size_t ft = ft_strlen(s);
    size_t libc = strlen(s);

    result(ft == libc, "%-22s ft=%zu libc=%zu", label, ft, libc);
}

static void suite_strlen(void) {
    char *big;

    title("ft_strlen");
    test_strlen("empty", "");
    test_strlen("one char", "a");
    test_strlen("hello world", "Hello, World!");
    test_strlen("stops at first \\0", "abc\0def");
    test_strlen("high bytes", "\xff\x80\x7f");
    test_strlen("newlines/tabs", "a\nb\tc\n");

    big = malloc(100001);
    if (!big)
        return;
    memset(big, 'z', 100000);
    big[100000] = '\0';
    test_strlen("100000 chars", big);
    free(big);
}

/* ---------------------------------------------------------------- strcpy */

/*
 * Both buffers are pre-filled with 'X' so we can check that strcpy
 * writes the '\0' and does NOT touch anything after it.
 */
static void test_strcpy(const char *label, const char *src) {
    size_t size = strlen(src) + 16;
    char *ft_dst = malloc(size);
    char *libc_dst = malloc(size);
    char *ret;
    int ok;

    if (!ft_dst || !libc_dst) {
        free(ft_dst);
        free(libc_dst);
        return;
    }
    memset(ft_dst, 'X', size);
    memset(libc_dst, 'X', size);

    ret = ft_strcpy(ft_dst, src);
    strcpy(libc_dst, src);

    ok = ret == ft_dst && memcmp(ft_dst, libc_dst, size) == 0;
    result(ok, "%-22s [%s] return==dst:%s", label, ft_dst, ret == ft_dst ? "yes" : "NO");
    free(ft_dst);
    free(libc_dst);
}

/* same check for a long string, without printing it */
static void test_strcpy_big(const char *src) {
    size_t size = strlen(src) + 16;
    char *ft_dst = malloc(size);
    char *libc_dst = malloc(size);
    char *ret;

    if (ft_dst && libc_dst) {
        memset(ft_dst, 'X', size);
        memset(libc_dst, 'X', size);
        ret = ft_strcpy(ft_dst, src);
        strcpy(libc_dst, src);
        result(ret == ft_dst && memcmp(ft_dst, libc_dst, size) == 0, "%-22s", "10000 chars");
    }
    free(ft_dst);
    free(libc_dst);
}

static void suite_strcpy(void) {
    char *big;

    title("ft_strcpy");
    test_strcpy("empty", "");
    test_strcpy("one char", "a");
    test_strcpy("hello world", "Hello, World!");
    test_strcpy("stops at first \\0", "abc\0def");
    test_strcpy("high bytes", "\xff\x80\x7f");

    big = malloc(10001);
    if (!big)
        return;
    memset(big, 'q', 10000);
    big[10000] = '\0';
    test_strcpy_big(big);
    free(big);
}

/* ---------------------------------------------------------------- strcmp */

/* strcmp only promises the SIGN, so compare signs */
static void test_strcmp(const char *label, const char *s1, const char *s2) {
    int ft = ft_strcmp(s1, s2);
    int libc = strcmp(s1, s2);

    result(sign(ft) == sign(libc), "%-22s ft=%d libc=%d", label, ft, libc);
}

static void suite_strcmp(void) {
    title("ft_strcmp");
    test_strcmp("equal", "abc", "abc");
    test_strcmp("both empty", "", "");
    test_strcmp("s1 empty", "", "abc");
    test_strcmp("s2 empty", "abc", "");
    test_strcmp("s1 is prefix", "ab", "abc");
    test_strcmp("s2 is prefix", "abc", "ab");
    test_strcmp("last char differs", "abd", "abc");
    test_strcmp("first char differs", "xbc", "abc");
    test_strcmp("case matters", "abc", "ABC");
    test_strcmp("unsigned: \\xff > a", "\xff", "a");
    test_strcmp("unsigned: a < \\xff", "a", "\xff");
    test_strcmp("unsigned: \\x80 > \\x7f", "\x80", "\x7f");
    test_strcmp("stops at first \\0", "abc\0x", "abc\0y");
}

/* ----------------------------------------------------------------- write */

/*
 * Writes go into a pipe instead of the terminal, so we can read back
 * exactly which bytes were written and keep the output clean.
 */
static void test_write_pipe(const char *label, const char *buf, size_t count) {
    int ft_pipe[2], libc_pipe[2];
    char ft_out[256] = {0}, libc_out[256] = {0};
    ssize_t ft, libc;
    int ft_errno, libc_errno;

    if (pipe(ft_pipe) < 0 || pipe(libc_pipe) < 0)
        return;

    errno = 0;
    ft = ft_write(ft_pipe[1], buf, count);
    ft_errno = errno;
    errno = 0;
    libc = write(libc_pipe[1], buf, count);
    libc_errno = errno;

    close(ft_pipe[1]);
    close(libc_pipe[1]);
    if (read(ft_pipe[0], ft_out, sizeof(ft_out) - 1) < 0 ||
        read(libc_pipe[0], libc_out, sizeof(libc_out) - 1) < 0)
        ft_out[0] = '?';
    close(ft_pipe[0]);
    close(libc_pipe[0]);

    result(ft == libc && ft_errno == libc_errno && strcmp(ft_out, libc_out) == 0,
           "%-22s ret ft=%zd libc=%zd | written [%s]", label, ft, libc, ft_out);
}

static void test_write_error(const char *label, int fd, const void *buf, size_t count) {
    ssize_t ft, libc;
    int ft_errno, libc_errno;

    errno = 0;
    ft = ft_write(fd, buf, count);
    ft_errno = errno;
    errno = 0;
    libc = write(fd, buf, count);
    libc_errno = errno;

    result(ft == libc && ft_errno == libc_errno, "%-22s ft=%zd errno=%d (%s) | libc=%zd errno=%d",
           label, ft, ft_errno, strerror(ft_errno), libc, libc_errno);
}

static void suite_write(int with_null) {
    int fd;

    title("ft_write");
    test_write_pipe("normal", "hello", 5);
    test_write_pipe("count 0", "hello", 0);
    test_write_pipe("partial count", "hello", 3);
    test_write_pipe("longer string", "Hello, World!", 13);

    test_write_error("fd -1 (EBADF)", -1, "hello", 5);
    test_write_error("fd 4242 (EBADF)", 4242, "hello", 5);

    fd = open("/dev/null", O_RDONLY);
    test_write_error("read-only fd (EBADF)", fd, "hello", 5);
    close(fd);

    /* a successful call must leave errno alone */
    errno = 1234;
    fd = open("/dev/null", O_WRONLY);
    ft_write(fd, "x", 1);
    result(errno == 1234, "%-22s errno stays %d", "success keeps errno", errno);
    close(fd);

    if (with_null)
        test_write_error("NULL buf (EFAULT)", 1, NULL, 5);

    printf("  visual check, next line must say \"ft_write to stdout\":\n  ");
    fflush(stdout);
    ft_write(1, "ft_write to stdout\n", 19);
}

/* ------------------------------------------------------------------ read */

#define READ_FILE "libasm_read_test.txt"

/*
 * Opens the same file twice (or uses a bad fd), reads with ft_read and
 * read, and compares return value, errno and the bytes read.
 */
static void test_read(const char *label, const char *path, int bad_fd, size_t count,
                      int null_buf) {
    char ft_buf[64] = {0}, libc_buf[64] = {0};
    int ft_fd = bad_fd, libc_fd = bad_fd;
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

    result(ft == libc && ft_errno == libc_errno && memcmp(ft_buf, libc_buf, sizeof(ft_buf)) == 0,
           "%-22s ft=%zd errno=%d [%s] | libc=%zd errno=%d", label, ft, ft_errno, ft_buf, libc,
           libc_errno);

    if (path) {
        close(ft_fd);
        close(libc_fd);
    }
}

/* reading in small chunks must move through the file and end with 0 (EOF) */
static void test_read_chunks(void) {
    char buf[8];
    char all[64] = {0};
    ssize_t r;
    size_t total = 0;
    int calls = 0;
    int fd = open(READ_FILE, O_RDONLY);

    while ((r = ft_read(fd, buf, 4)) > 0 && total + r < sizeof(all)) {
        memcpy(all + total, buf, r);
        total += r;
        calls++;
    }
    close(fd);
    result(r == 0 && strcmp(all, "Hello, World!") == 0,
           "%-22s %d calls of 4 bytes -> [%s], then 0 (EOF)", "read in chunks", calls, all);
}

static void suite_read(int with_null) {
    FILE *f;
    int fd;

    title("ft_read");
    f = fopen(READ_FILE, "w");
    if (!f)
        return;
    fputs("Hello, World!", f);
    fclose(f);

    test_read("part of file", READ_FILE, 0, 5, 0);
    test_read("whole file", READ_FILE, 0, 13, 0);
    test_read("more than file", READ_FILE, 0, 50, 0);
    test_read("count 0", READ_FILE, 0, 0, 0);
    test_read_chunks();
    test_read("fd -1 (EBADF)", NULL, -1, 5, 0);
    test_read("fd 4242 (EBADF)", NULL, 4242, 5, 0);
    test_read("directory (EISDIR)", ".", 0, 5, 0);

    fd = open("/dev/null", O_WRONLY);
    test_read("write-only fd (EBADF)", NULL, fd, 5, 0);
    close(fd);

    if (with_null)
        test_read("NULL buf (EFAULT)", READ_FILE, 0, 5, 1);

    remove(READ_FILE);
}

/* ---------------------------------------------------------------- strdup */

static void test_strdup(const char *label, const char *s) {
    char *dup = ft_strdup(s);
    int ok;

    if (!dup) {
        result(0, "%-22s returned NULL", label);
        return;
    }
    /* same content, but a NEW block of memory */
    ok = strcmp(dup, s) == 0 && dup != s;
    result(ok, "%-22s [%s] new pointer:%s", label, dup, dup != s ? "yes" : "NO");
    free(dup);
}

static void suite_strdup(void) {
    char *big;
    char *dup;

    title("ft_strdup");
    test_strdup("empty", "");
    test_strdup("one char", "a");
    test_strdup("hello world", "Hello, World!");
    test_strdup("high bytes", "\xff\x80\x7f");

    /* the copy must be independent from the original */
    {
        char original[] = "change me";

        dup = ft_strdup(original);
        original[0] = 'X';
        result(dup && strcmp(dup, "change me") == 0, "%-22s copy unchanged: [%s]",
               "independent copy", dup ? dup : "(null)");
        free(dup);
    }

    big = malloc(100001);
    if (!big)
        return;
    memset(big, 'w', 100000);
    big[100000] = '\0';
    dup = ft_strdup(big);
    result(dup && strcmp(dup, big) == 0, "%-22s", "100000 chars");
    free(dup);
    free(big);
}

/* ------------------------------------------------------------------ main */

int main(int argc, char **argv) {
    int with_null = argc > 1 && strcmp(argv[1], "null") == 0;

    suite_strlen();
    suite_strcpy();
    suite_strcmp();
    suite_write(with_null);
    suite_read(with_null);
    suite_strdup();

    printf("\n" BOLD "Result: %s%d OK" RESET BOLD ", %s%d KO" RESET "\n", GREEN, g_ok,
           g_ko ? RED : GREEN, g_ko);
    if (!with_null)
        printf("(NULL-buffer tests skipped: run ./test_libasm null)\n");
    return g_ko != 0;
}
