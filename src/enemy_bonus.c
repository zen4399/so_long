#include "so_long.h"
#include <stdlib.h>

void    init_enemies(t_game *g)
{
    int     y;
    int     x;
    t_enemy *enemy;

    g->enemies = NULL;
    y = 0;
    while (y < g->map.height)
    {
        x = 0;
        while (x < g->map.width)
        {
            if (g->map.grid[y][x] == 'M')
            {
                enemy = malloc(sizeof(t_enemy));
                if (!enemy)
                    error_exit("malloc enemy");
                enemy->x = x;
                enemy->y = y;
                enemy->move_counter = 0;
                enemy->next = g->enemies;
                g->enemies = enemy;
                g->map.grid[y][x] = EMPTY;
            }
            x++;
        }
        y++;
    }
}

static int      can_move(t_game *g, int x, int y)
{
    if (x < 0 || x >= g->map.width || y < 0 || y >= g->map.height)
        return (0);
    if (g->map.grid[y][x] == WALL)
        return (0);
    return (1);
}

void    move_enemies(t_game *g)
{
    t_enemy *cur;
    int     dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    int     dir;
    int     nx;
    int     ny;

    cur = g->enemies;
    while (cur)
    {
        cur->move_counter++;
        if (cur->move_counter >= 30)
        {
            dir = rand() % 4;
            nx = cur->x + dirs[dir][0];
            ny = cur->y + dirs[dir][1];
            if (can_move(g, nx, ny))
            {
                cur->x = nx;
                cur->y = ny;
            }
            cur->move_counter = 0;
        }
        cur = cur->next;
    }
}

void    draw_enemies(t_game *g)
{
    t_enemy *cur;

    cur = g->enemies;
    while (cur)
    {
        mlx_put_image_to_window(g->mlx, g->win, g->img_enemy,
            cur->x * TILE, cur->y * TILE);
        cur = cur->next;
    }
}

int     check_enemy_collision(t_game *g)
{
    t_enemy *cur;

    cur = g->enemies;
    while (cur)
    {
        if (cur->x == g->map.player_pos.x && cur->y == g->map.player_pos.y)
            return (1);
        cur = cur->next;
    }
    return (0);
}

void    free_enemies(t_enemy *en)
{
    t_enemy *tmp;

    while (en)
    {
        tmp = en->next;
        free(en);
        en = tmp;
    }
}
