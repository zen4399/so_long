#include "get_next_line.h"

size_t  gnl_strlen(const char *s)
{
    size_t i = 0;
    if (!s)
        return 0;
    while (s[i])
        i++;
    return i;
}

char    *gnl_strchr(const char *s, int c)
{
    if (!s)
        return NULL;
    while (*s)
    {
        if (*s == (char)c)
            return (char *)s;
        s++;
    }
    if (c == '\0')
        return (char *)s;
    return NULL;
}

char    *gnl_strjoin(const char *s1, const char *s2)
{
    size_t len1 = gnl_strlen(s1);
    size_t len2 = gnl_strlen(s2);
    char    *res = malloc(len1 + len2 + 1);
    size_t i;

    if (!res)
        return NULL;
    i = 0;
    while (i < len1)
    {
        res[i] = s1[i];
        i++;
    }
    i = 0;
    while (i < len2)
    {
        res[len1 + i] = s2[i];
        i++;
    }
    res[len1 + len2] = '\0';
    return res;
}

char    *gnl_substr(const char *s, unsigned int start, size_t len)
{
    size_t slen = gnl_strlen(s);
    char    *sub;
    size_t i;

    if (!s)
        return NULL;
    if (start >= slen)
    {
        sub = malloc(1);
        if (!sub)
            return NULL;
        sub[0] = 0;
        return sub;
    }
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
