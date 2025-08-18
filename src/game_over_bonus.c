#include "so_long.h"

void	show_game_over(t_game *g)
{
	mlx_string_put(g->mlx, g->win, g->map.width * 3 - 100, g->map.height * 32
		- 100, 0xFFFFFF, "GAME OVER!");
	mlx_string_put(g->mlx, g->win, g->map.width * 32 - 120, g->map.height * 32
		- 80, 0xFFFFFF, "R - Retry, ESC - Exit");
}

void	restart_game(t_game *g)
{
	int	i;
	int	j;

	i = 0;
	while (i < g->map.height)
	{
		j = 0;
		while (j < g->map.width)
		{
			if (g->map[i][j] == PLAYER)
			{
				g->map.player_pos.x = j;
				g->map.player_pos.y = i;
				break ;
			}
			j++;
		}
		i++;
	}
	g->map.collected = 0;
	g->move_count = 0;
	g->game_over = 0;
	g->game_won = 0;
	i = 0;
	while (i < g->map.height)
	{
		j = 0;
		while (j < g->map.width)
		{
			if (g->map[i][j] == EMPTY)
				g->map[i][j] = COLLECTIBLE;
			j++;
		}
		i++;
	}
	free_enemies(g);
	init_enemies(g);
}
