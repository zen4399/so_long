#include "get_next_line.h"

static char *read_to_stash(int fd, char *stash)
{
    char    buf[BUFFER_SIZE + 1];
    ssize_t bytes;
    char    *tmp;

    bytes = 1;
    while (!gnl_strchr(stash, '\n') && bytes > 0)
    {
        bytes = read(fd, buf, BUFFER_SIZE);
        if (bytes < 0)
            return (free(stash), NULL);
        buf[bytes] = '\0';
        tmp = gnl_strjoin(stash, buf);
        free(stash);
        stash = tmp;
        if (!stash)
            return NULL;
    }
    return stash;
}

static char *extract_line(char *stash)
{
    size_t len = 0;
    if (!stash || !stash[0])
        return NULL;
    while (stash[len] && stash[len] != '\n')
        len++;
    if (stash[len] == '\n')
        len++;
    return gnl_substr(stash, 0, len);
}

static char *update_stash(char *stash)
{
    size_t len = 0;
    char    *new_stash;

    while (stash[len] && stash[len] != '\n')
        len++;
    if (stash[len] == '\n')
        len++;
    if (!stash[len])
    {
        free(stash);
        return NULL;
    }
    new_stash = gnl_substr(stash, len, gnl_strlen(stash) - len);
    free(stash);
    return new_stash;
}

char    *get_next_line(int fd)
{
    static char *stash;
    char        *line;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return NULL;
    stash = read_to_stash(fd, stash);
    if (!stash)
        return NULL;
    line = extract_line(stash);
    stash = update_stash(stash);
    return line;
}
