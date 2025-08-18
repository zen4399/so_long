#include "X11/X.h"
#include "so_long.h"
#include <stdio.h>
#include <time.h>

static int      close_window(t_game *g)
{
        destroy_images(g);
        mlx_destroy_window(g->mlx, g->win);
        free_map(&g->map);
        free_enemies(g->enemies);
        exit(EXIT_SUCCESS);
}

static void     init_game(t_game *g, char *map_path)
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
        init_enemies(g);
        render_map(g);
}
int     main(int argc, char **argv)
{
        t_game g;

        if (argc != 2)
                error_exit("Usage: ./so_long <map.ber>");
        srand(time(NULL));
        init_game(&g, argv[1]);
        mlx_hook(g.win, DestroyNotify, 0, close_window, &g);
        mlx_key_hook(g.win, handle_key, &g);
        mlx_loop_hook(g.mlx, game_loop, &g);
        mlx_loop(g.mlx);
        return (0);
}
