#include <stdio.h>
#include <stdlib.h>

char	**alloc_grid(int height, int width)
{
	int		i;
	char	**grid;

	grid = malloc(sizeof(char *) * height);
	if (!grid)
	{
		perror("malloc grid");
		exit(EXIT_FAILURE);
	}
	i = 0;
	while (i < height)
	{
		grid[i] = malloc(sizeof(char) * (width + 1));
		if (!grid[i])
		{
			perror("malloc row");
			exit(EXIT_FAILURE);
		}
		i++;
	}
	return (grid);
}
int	main(void)
{
	int height = 5;
	int width = 5;
	int i, j;
	char **grid;
	grid = alloc_grid(height, width);
	i = 0;
	while (i < height)
	{
		j = 0;
		while (j < width)
		{
			grid[i][j] = 'A' + i;
			j++;
		}
		grid[i][width] = '\0';
		i++;
	}
	i = 0;
	while (i < height)
	{
		printf("%s\n", grid[i]);
		i++;
	}
	i = 0;
	while (i < height)
	{
		free(grid[i]);
		i++;
	}
	free(grid);
	return (EXIT_SUCCESS);
}