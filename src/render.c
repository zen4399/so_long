#include "so_long.h"
#include <stdio.h>

static void	draw_hud(t_game *g)
{
#ifdef BONUS
	char	buf[64];

	snprintf(buf, sizeof(buf), "Moves: %d", g->move_count);
	mlx_string_put(g->mlx, g->win, 10, 20, 0xFFFFFF, buf);
#else
	(void)g;
#endif
}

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
	{
#ifdef BONUS
		if (g->player_frame && g->img_player2)
			img = g->img_player2;
		else
			img = g->img_player;
#else
		img = g->img_player;
#endif
	}
	if (img)
		mlx_put_image_to_window(g->mlx, g->win, img, x * TILE, y * TILE);
}

void	render_map(t_game *g)
{
	int	x;
	int	y;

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
#ifdef BONUS
	draw_enemies(g);
	draw_hud(g);
#else
	(void)draw_hud;
#endif
}
