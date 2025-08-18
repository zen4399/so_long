#include "X11/X.h"
#include "so_long.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static int	close_window(t_game *g)
{
#ifdef BONUS
	free_enemies(g);
#endif
	destroy_images(g);
	mlx_destroy_window(g->mlx, g->win);
	free_map(&g->map);
	exit(EXIT_SUCCESS);
}

#ifdef BONUS
static int	tick(t_game *g)
{
	if (!g->game_over && !g->game_won)
	{
		move_enemies(g);
		if (check_enemy_collision(g))
		{
			g->game_over = 1;
			show_game_over(g);
			return (0);
		}
	}
	g->frame_counter++;
	render_map(g);
	return (0);
}
#endif

static void	init_game(t_game *g, char *map_path)
{
	g->mlx = mlx_init();
	if (!g->mlx)
		error_exit("Failed to initialize MLX");
	parse_map(map_path, &g->map);
	g->move_count = 0;
	g->window_width = g->map.width * TILE;
	g->window_height = g->map.height * TILE;
	g->win = mlx_new_window(g->mlx, g->window_width, g->window_height,
			"so_long");
	if (!g->win)
		error_exit("Failed to create window");
	load_all_images(g);
#ifdef BONUS
	g->game_over = 0;
	g->game_won = 0;
	g->frame_counter = 0;
	g->player_frame = 0;
	g->enemies = NULL;
	srand((unsigned int)time(NULL));
	init_enemies(g);
	mlx_loop_hook(g->mlx, tick, g);
#endif
	render_map(g);
}

int	main(int argc, char **argv)
{
	t_game	g;

	if (argc != 2)
		error_exit("Usage: ./so_long <map.ber>");
	init_game(&g, argv[1]);
	mlx_hook(g.win, DestroyNotify, 0, close_window, &g);
	mlx_key_hook(g.win, handle_key, &g);
	mlx_loop(g.mlx);
	return (0);
}
