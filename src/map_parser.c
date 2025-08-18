/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 03:24:54 by izen              #+#    #+#             */
/*   Updated: 2025/07/12 12:41:38 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "so_long.h"
#include <fcntl.h>
#include <unistd.h>

// void	error_exit(const char *msg)
// {
// 	write(STDERR_FILENO, "Error\n", 6);
// 	perror(msg);
// 	exit(EXIT_FAILURE);
// }

// static char	**alloc_grid(int h, int w)
// {
// 	int		i;
// 	char	**g;

// 	g = malloc(sizeof(char *) * h);
// 	if (!g)
// 		error_exit("malloc grid");
// 	i = 0;
// 	while (i < h)
// 	{
// 		g[i] = malloc(sizeof(char) * (w + 1));
// 		if (!g[i])
// 			error_exit("malloc row");
// 		i++;
// 	}
// 	return (g);
// }

// void	parse_map(const char *path, t_map *m)
// {
// 	int		fd;
// 	char	*line;
// 	int		row;

// 	fd = open(path, O_RDONLY);
// 	row = 0;
// 	if (fd < 0)
// 		error_exit("open map");
// 	m->height = 0;
// 	m->width = 0;
// 	while ((line = get_next_line(fd)))
// 	{
// 		if (m->height == 0)
// 		{
// 			m->width = ft_strlen(line) - 1;
// 		}
// 		else if ((int)ft_strlen(line) - 1 != m->width)
// 		{
// 			error_exit("Map is not rectangular");
// 		}
// 		m->height++;
// 		free(line);
// 	}
// 	if (m->height < 3 || m->width < 3)
// 	{
// 		error_exit("Map is too small");
// 	}
// 	lseek(fd, 0, SEEK_SET);
// 	m->grid = alloc_grid(m->height, m->width);
// 	init_map_counts(m);
// 	while ((line = get_next_line(fd)))
// 	{
// 		check_and_fill_row(m, row, line);
// 		row++;
// 		free(line);
// 	}
// 	close(fd);
// 	check_boundaries(m);
// 	if (m->cnt_player != 1 || m->cnt_exit != 1 || m->cnt_col < 1)
// 	{
// 		error_exit("Invalid counts of P/E/C");
// 	}
// 	if (!is_path_valid(m))
// 	{
// 		error_exit("No valid path from P to E");
// 	}
// }

// void	check_and_fill_row(t_map *m, int y, const char *line)
// {
// 	int	x;

// 	x = 0;
// 	while (x < m->width)
// 	{
// 		if (line[x] == 'P')
// 		{
// 			m->start_x = x;
// 			m->start_y = y;
// 			m->cnt_player++;
// 		}
// 		else if (line[x] == 'E')
// 		{
// 			m->cnt_exit++;
// 		}
// 		else if (line[x] == 'C')
// 		{
// 			m->cnt_col++;
// 		}
// 		else if (line[x] != '0' && line[x] != '1')
// 		{
// 			error_exit("Invalid character in map");
// 		}
// 		m->grid[y][x] = line[x];
// 		x++;
// 	}
// 	m->grid[y][m->width] = '\0';
// }

// void	check_boundaries(t_map *m)
// {
// 	int	x;
// 	int	y;

// 	x = 0;
// 	while (x < m->width)
// 	{
// 		if (m->grid[0][x] != '1' || m->grid[m->height - 1][x] != '1')
// 		{
// 			error_exit("Map not enclosed by walls");
// 		}
// 		x++;
// 	}
// 	y = 1;
// 	while (y < m->height - 1)
// 	{
// 		if (m->grid[y][0] != '1' || m->grid[y][m->width - 1] != '1')
// 		{
// 			error_exit("Map not enclosed by walls");
// 		}
// 		y++;
// 	}
// }

// #include <stdbool.h>

// typedef struct s_pos
// {
// 	int y, x;
// }			t_pos;

// bool	is_path_valid(t_map *m)
// {
// 	bool		**vis;
// 	int			top;
// 	t_pos		*stack;
// 	t_pos		p;
// 	int			i;
// 	int			ny;
// 	int			nx;
// 	int			y;
// 	int			x;
// 	const int	dy[4] = {1, -1, 0, 0};
// 	const int	dx[4] = {0, 0, 1, -1};
// 	bool		ok;

// 	i = 0;
// 	vis = alloc_bool_grid(m->height, m->width);
// 	top = 0;
// 	stack = malloc(sizeof *stack * m->height * m->width);
// 	if (!stack)
// 		error_exit("malloc stack");
// 	vis[m->start_y][m->start_x] = true;
// 	stack[top++] = (t_pos){m->start_y, m->start_x};
// 	while (top > 0)
// 	{
// 		p = stack[--top];
// 		i = 0;
// 		while (i < 4)
// 		{
// 			ny = p.y + dy[i];
// 			nx = p.x + dx[i];
// 			if (ny < 0 || ny >= m->height || nx < 0 || nx >= m->width)
// 			{
// 				i++;
// 				continue ;
// 			}
// 			if (vis[ny][nx] || m->grid[ny][nx] == '1')
// 			{
// 				i++;
// 				continue ;
// 			}
// 			vis[ny][nx] = true;
// 			stack[top++] = (t_pos){ny, nx};
// 			i++;
// 		}
// 	}
// 	ok = true;
// 	y = 0;
// 	while (y < m->height && ok)
// 	{
// 		x = 0;
// 		while (x < m->width)
// 		{
// 			if ((m->grid[y][x] == 'C' || m->grid[y][x] == 'E') && !vis[y][x])
// 			{
// 				ok = false;
// 			}
// 			x++;
// 		}
// 		y++;
// 	}
// 	free(stack);
// 	free_bool_grid(vis, m->height);
// 	return (ok);
// }

// void	free_map(t_map *m)
// {
// 	int i;
// 	i = 0;
// 	while (i < m->height)
// 	{
// 		free(m->grid[i]);
// 		i++;
// 	}
// 	free(m->grid);
// }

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
