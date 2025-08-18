#include "so_long.h"

void	put_image_by_char(t_game *g, char c, int x, int y)
{
	void	*img;

	img = NULL;
	if (c == WALL)
		img = g->img_wall;
	else if (c == EMPTY)
		img = g->img_space;
	else if (c == COLLECTIBLE)
		img = g->img_col;
	else if (c == EXIT)
		img = g->img_exit;
	else if (c == PLAYER)
		img = g->img_player;
	if (img)
		mlx_put_image_to_window(g->mlx, g->win, img, x * TILE, y * TILE);
}

void	render_map(t_game *g)
{
	int x;
	int y;

	y = 0;
	while (y < g->map.height)
	{
		x = 0;
		while (x < g->map.width)
		{
			put_image_by_char(g, g->map.grid[y][x], x, y);
			x++;
		}
		y++;
	}
}