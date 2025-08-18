#include "so_long.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void	error_exit(const char *msg)
{
	write(STDERR_FILENO, "Error\n", 6);
	perror(msg);
	exit(EXIT_FAILURE);
}

t_pos	invalid_pos(void)
{
	t_pos	pos;

	pos.x = INVALID_POS;
	pos.y = INVALID_POS;
	return (pos);
}

void	init_map(t_map *m)
{
	m->cnt_player = 0;
	m->cnt_exit = 0;
	m->cnt_col = 0;
	m->player_pos = invalid_pos();
	m->grid = NULL;
	m->height = 0;
	m->width = 0;
}

void	free_map(t_map *m)
{
	int	i;

	i = 0;
	while (i < m->height)
	{
		free(m->grid[i]);
		i++;
	}
	free(m->grid);
}

void	print_map(t_map *m)
{
	int i;

	printf("Map Size: %d x %d\n", m->height, m->width);
	printf("Player: %d, Exit: %d, Collectibles: %d\n", m->cnt_player,
		m->cnt_exit, m->cnt_col);
	i = 0;
	while (i < m->height)
	{
		printf("%s\n", m->grid[i]);
		i++;
	}
}