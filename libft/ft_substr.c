#include "libft.h"

char    *ft_substr(const char *s, unsigned int start, size_t len)
{
    size_t slen;
    char    *sub;
    size_t i;

    if (!s)
        return NULL;
    slen = ft_strlen(s);
    if (start >= slen)
        return ft_strdup("");
    if (len > slen - start)
        len = slen - start;
    sub = malloc(len + 1);
    if (!sub)
        return NULL;
    i = 0;
    while (i < len)
    {
        sub[i] = s[start + i];
        i++;
    }
    sub[len] = '\0';
    return sub;
}
