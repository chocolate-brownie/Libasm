#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t ft_strlen(const char *s);
char *ft_strcpy(char *dst, const char *src);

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
  printf("ft: [%s] | libc: [%s]\n", ft_strcpy(ft_dest, msg),
         strcpy(libc_dest, msg));
  free(ft_dest);
  free(libc_dest);
  return (0);
}
