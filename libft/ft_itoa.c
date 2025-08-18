#include "libft.h"

static int  num_len(int n)
{
    int len;

    len = (n <= 0);
    while (n)
    {
        len++;
        n /= 10;
    }
    return len;
}

char    *ft_itoa(int n)
{
    int     len;
    char    *res;
    long    num;

    len = num_len(n);
    res = malloc(len + 1);
    if (!res)
        return NULL;
    res[len] = '\0';
    num = n;
    if (num < 0)
    {
        res[0] = '-';
        num = -num;
    }
    if (num == 0)
        res[0] = '0';
    while (num)
    {
        res[--len] = '0' + (num % 10);
        num /= 10;
    }
    return res;
}
