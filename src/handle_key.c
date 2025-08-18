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
	printf("Moves: %d\n", ++g->move_count);
	render_map(g);
}

int	handle_key(int key, t_game *g)
{
#ifdef BONUS
	if (g->game_over)
	{
		if (key == 'r' || key == 'R')
		{
			restart_game(g);
			render_map(g);
			return (0);
		}
		if (key == KEY_ESC)
			exit(EXIT_SUCCESS);
		return (0);
	}
#endif
	if (key == KEY_ESC)
		exit(EXIT_SUCCESS);
	else if (key == 'w' || key == 'W' || key == 65362)
		move_player(g, 0, -1);
	else if (key == 's' || key == 'S' || key == 65364)
		move_player(g, 0, 1);
	else if (key == 'a' || key == 'A' || key == 65361)
		move_player(g, -1, 0);
	else if (key == 'd' || key == 'D' || key == 65363)
		move_player(g, 1, 0);
	return (0);
}
