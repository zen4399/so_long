#include "so_long.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

char	**alloc_grid(int h, int w)
{
	int		i;
	char	**g;

	g = malloc(sizeof(char *) * h);
	if (!g)
		error_exit("malloc grid");
	i = 0;
	while (i < h)
	{
		g[i] = malloc(sizeof(char) * (w + 1));
		if (!g[i])
			error_exit("malloc row");
		i++;
	}
	return (g);
}

bool	**alloc_bool_grid(int h, int w)
{
	bool **vis;
	int i;
	int j;

	vis = malloc(sizeof(bool *) * h);
	if (!vis)
		error_exit("malloc vis");
	i = 0;
	while (i < h)
	{
		vis[i] = malloc(sizeof(bool) * w);
		if (!vis[i])
			error_exit("malloc vis row");
		j = 0;
		while (j < w)
		{
			vis[i][j] = false;
			j++;
		}
		i++;
	}
	return (vis);
}