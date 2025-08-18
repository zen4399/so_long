#include "so_long.h"
#include <stdio.h>
#include <stdlib.h>

int     game_loop(t_game *g)
{
    move_enemies(g);
    if (check_enemy_collision(g))
    {
        printf("Game Over\n");
        destroy_images(g);
        free_map(&g->map);
        free_enemies(g->enemies);
        exit(EXIT_FAILURE);
    }
    render_map(g);
    return (0);
}
