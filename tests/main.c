#include "so_long.h"
#include <mlx.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct s_game
{
	void	*mlx;
	void	*win;
	void	*img_floor;
	void	*img_wall;
	void	*img_player;
	void	*img_collect;
	void	*img_exit;
	t_map	map;
	int		tile_w;
	int		tile_h;
}			t_game;

static int	handle_exit(void *param)
{
	(void)param;
	exit(EXIT_SUCCESS);
	return (0);
}

static int	handle_key(int key, void *param)
{
	t_game	*g;

	g = param;
	if (key == 65307)
	{
		exit(EXIT_SUCCESS);
	}
	(void)g;
	return (0);
}

static void	load_textures(t_game *g)
{
	g->img_floor = mlx_xpm_file_to_image(g->mlx, "textures/floor.xpm",
			&g->tile_w, &g->tile_h);
	if (!g->img_floor)
	{
		error_exit("floor.xpm");
	}
	g->img_wall = mlx_xpm_file_to_image(g->mlx, "textures/wall.xpm", &g->tile_w,
			&g->tile_h);
	if (!g->img_wall)
	{
		error_exit("wall.xpm");
	}
	g->img_player = mlx_xpm_file_to_image(g->mlx, "textures/player.xpm",
			&g->tile_w, &g->tile_h);
	if (!g->img_player)
	{
		error_exit("player.xpm");
	}
	g->img_collect = mlx_xpm_file_to_image(g->mlx, "textures/colletible.xpm",
			&g->tile_w, &g->tile_h);
	if (!g->img_collect)
	{
		error_exit("collectible.xpm");
	}
	g->img_exit = mlx_xpm_file_to_image(g->mlx, "textures/exit.xpm", &g->tile_w,
			&g->tile_h);
	if (!g->img_exit)
	{
		error_exit("exit.xpm");
	}
}
static void	render_map(t_game *g)
{
	void	*tex;
	char	cell;

	for (int y = 0; y < g->map.height; y++)
	{
		for (int x = 0; x < g->map.width; x++)
		{
			tex = NULL;
			cell = g->map.grid[y][x];
			if (cell == '1')
				tex = g->img_wall;
			else if (cell == '0')
				tex = g->img_floor;
			else if (cell == 'P')
				tex = g->img_player;
			else if (cell == 'C')
				tex = g->img_collect;
			else if (cell == 'E')
				tex = g->img_exit;
			mlx_put_image_to_window(g->mlx, g->win, tex, x * g->tile_w, y
				* g->tile_h);
		}
	}
}

int	main(int argc, char **argv)
{
	t_game game;
	if (argc != 2)
	{
		fprintf(stderr, "Usage: %s <map.ber>\n", argv[0]);
		return (EXIT_FAILURE);
	}

	parse_map(argv[1], &game.map);

	game.mlx = mlx_init();
	if (!game.mlx)
	{
		error_exit("mlx_init failed");
	}

	game.tile_w = 64;
	game.tile_h = 64;
	game.win = mlx_new_window(game.mlx, game.map.width * game.tile_w,
			game.map.height * game.tile_h, "so_long");
	if (!game.win)
	{
		error_exit("mlx_new_window failed");
	}
	load_textures(&game);
	render_map(&game);
	mlx_key_hook(game.win, handle_key, &game);
	mlx_hook(game.win, 17, 0, handle_exit, &game);
	mlx_loop(game.mlx);

	return (0);
}