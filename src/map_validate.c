#include "so_long.h"
#include <stdbool.h>

static int	is_valid_tile_char(char c)
{
	if (c == EMPTY || c == WALL || c == COLLECTIBLE || c == EXIT || c == PLAYER)
		return (1);
#ifdef BONUS
	if (c == 'M')
		return (1);
#endif
	return (0);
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

bool	check_unreachable(t_map *m, bool **vis)
{
	bool	ok;
	int		y;
	int		x;

	ok = true;
	y = 0;
	while (y < m->height && ok)
	{
		x = 0;
		while (x < m->width)
		{
			if ((m->grid[y][x] == 'C' || m->grid[y][x] == 'E') && !vis[y][x])
			{
				ok = false;
				break ;
			}
			x++;
		}
		y++;
	}
	return (ok);
}

bool	is_path_valid(t_map *m)
{
	bool	**vis;
	bool	ok;
	int		i;

	vis = alloc_bool_grid(m->height, m->width);
	dfs(m, vis, m->player_pos.y, m->player_pos.x);
	ok = check_unreachable(m, vis);
	i = 0;
	while (i < m->height)
	{
		free(vis[i]);
		i++;
	}
	free(vis);
	return (ok);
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
		else if (!is_valid_tile_char(line[x]))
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
