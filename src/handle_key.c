#include "so_long.h"
#include <stdio.h>
#include <stdlib.h>

void	move_player(t_game *g, int dx, int dy)
{
	int		nx;
	int		ny;
	char	next;

	nx = g->map.player_pos.x + dx;
	ny = g->map.player_pos.y + dy;
	next = g->map.grid[ny][nx];
	if (next == WALL)
		return ;
	if (next == COLLECTIBLE)
	{
		g->map.collected++;
	}
	if (next == EXIT)
	{
		if (g->map.collected == g->map.cnt_col)
		{
			printf("Moves: %d\n", ++g->move_count);
			printf("You Win!\n");
			exit(EXIT_SUCCESS);
		}
		return ;
	}
        g->map.grid[g->map.player_pos.y][g->map.player_pos.x] = EMPTY;
        g->map.player_pos.x = nx;
        g->map.player_pos.y = ny;
        g->map.grid[ny][nx] = PLAYER;
        g->move_count++;
        printf("Moves: %d\n", g->move_count);
        if (check_enemy_collision(g))
        {
                printf("Game Over\n");
                exit(EXIT_FAILURE);
        }
        render_map(g);
}

int	handle_key(int key, t_game *g)
{
	if (key == 65307) // ESC key
		exit(EXIT_SUCCESS);
	else if (key == 'w' || key == 'W' || key == 65362) // Up arrow
		move_player(g, 0, -1);
	else if (key == 's' || key == 'S' || key == 65364) // Down arrow
		move_player(g, 0, 1);
	else if (key == 'a' || key == 'A' || key == 65361) // Left arrow
		move_player(g, -1, 0);
	else if (key == 'd' || key == 'D' || key == 65363) // Right arrow
		move_player(g, 1, 0);
	return (0);
}
