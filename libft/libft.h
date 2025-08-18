#ifndef LIBFT_H
#define LIBFT_H
#include <stdlib.h>
#include <stddef.h>
size_t  ft_strlen(const char *s);
char    *ft_strdup(const char *s1);
char    *ft_strchr(const char *s, int c);
char    *ft_strjoin(const char *s1, const char *s2);
char    *ft_substr(const char *s, unsigned int start, size_t len);
char    *ft_itoa(int n);
#endif
