#include "get_next_line.h"
#include "so_long.h"
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void	error_exit(const char *msg)
{
	write(STDERR_FILENO, "Error\n", 6);
	perror(msg);
	exit(EXIT_FAILURE);
}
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

void	measure_map_size(int fd, t_map *m)
{
	char	*line;

	while ((line = get_next_line(fd)))
	{
		if (m->height == 0)
			m->width = ft_strlen(line) - 1;
		else if ((int)ft_strlen(line) - 1 != m->width)
		{
			free(line);
			error_exit("Map is not rectangular");
		}
		m->height++;
		free(line);
	}
	if (m->height < 3 || m->width < 3)
		error_exit("Map is too small");
}

void	parse_map(const char *path, t_map *m)
{
	int		fd;
	int		row;
	char	*line;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		error_exit("open map");
	init_map(m);
	measure_map_size(fd, m);
	lseek(fd, 0, SEEK_SET);
	m->grid = alloc_grid(m->height, m->width);
	row = 0;
	while ((line = get_next_line(fd)))
	{
		check_and_fill_row(m, row, line);
		row++;
		free(line);
	}
	close(fd);
	check_boundaries(m);
	if (m->cnt_player != 1 || m->cnt_exit != 1 || m->cnt_col < 1)
		error_exit("Invalid map counts");
	if (!is_path_valid(m))
		error_exit("No valid path from P to E");
}

void	check_and_fill_row(t_map *m, int y, const char *line)
{
	int	x;

	x = 0;
	while (x < m->width)
	{
		if (line[x] == PLAYER)
		{
			m->player_pos.x = x;
			m->player_pos.y = y;
			m->cnt_player++;
		}
		else if (line[x] == EXIT)
			m->cnt_exit++;
		else if (line[x] == COLLECTIBLE)
			m->cnt_col++;
		else if (line[x] != EMPTY && line[x] != WALL)
			error_exit("Invalid character in map");
		m->grid[y][x] = line[x];
		x++;
	}
	m->grid[y][m->width] = '\0';
}

void	check_boundaries(t_map *m)
{
	int	x;
	int	y;

	x = 0;
	while (x < m->width)
	{
		if (m->grid[0][x] != WALL || m->grid[m->height - 1][x] != WALL)
			error_exit("Map boundaries must be walls");
		x++;
	}
	y = 1;
	while (y < m->height - 1)
	{
		if (m->grid[y][0] != WALL || m->grid[y][m->width - 1] != WALL)
			error_exit("Map boundaries must be walls");
		y++;
	}
}

static void	dfs(t_map *m, bool **vis, int y, int x)
{
	static const int	dx[4] = {1, -1, 0, 0};
	static const int	dy[4] = {0, 0, 1, -1};
	int					ny;
	int					nx;
	int					i;

	if (x < 0 || x >= m->width || y < 0 || y >= m->height)
		return ;
	if (m->grid[y][x] == WALL || vis[y][x])
		return ;
	vis[y][x] = true;
	i = 0;
	while (i < 4)
	{
		ny = y + dy[i];
		nx = x + dx[i];
		dfs(m, vis, ny, nx);
		i++;
	}
}
bool	**alloc_bool_grid(int h, int w)
{
	bool	**vis;
	int		j;
	int		i;

	vis = malloc(sizeof(bool *) * h);
	if (!vis)
	{
		perror("malloc vis");
		exit(EXIT_FAILURE);
	}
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

bool	is_path_valid(t_map *m)
{
	bool	**vis;
	bool	ok;

	vis = alloc_bool_grid(m->height, m->width);
	ok = true;
	dfs(m, vis, m->player_pos.y, m->player_pos.x);
	for (int y = 0; y < m->height; y++)
	{
		for (int x = 0; x < m->width; x++)
		{
			if ((m->grid[y][x] == 'C' || m->grid[y][x] == 'E') && !vis[y][x])
			{
				ok = false;
				break ;
			}
		}
	}
	for (int i = 0; i < m->height; i++)
	{
		free(vis[i]);
	}
	free(vis);
	return (ok);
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
	int	i;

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

int	main(void)
{
	t_map map;
	const char *file = "../maps/valid_map.ber";

	parse_map(file, &map);
	print_map(&map);
	free_map(&map);
	return (0);
}