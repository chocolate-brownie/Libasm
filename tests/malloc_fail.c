/*
 * Checks ft_strdup when malloc fails.
 * This file replaces malloc for the whole program, so it must be built
 * separately from main.c:  make malloc_fail
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

char *ft_strdup(const char *s);

void *malloc(size_t size) {
    (void)size;
    errno = ENOMEM;
    return NULL;
}

int main(void) {
    char *dup;

    errno = 0;
    dup = ft_strdup("Hello, World!");
    printf("ft_strdup with failing malloc: returned %p, errno=%d (ENOMEM=%d) -> %s\n",
           (void *)dup, errno, ENOMEM, (!dup && errno == ENOMEM) ? "OK" : "KO");
    return dup != NULL || errno != ENOMEM;
}
