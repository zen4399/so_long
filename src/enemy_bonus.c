#include "so_long.h"

void	init_enemies(t_game *g)
{
	int		i;
	int		j;
	t_enemy	*enemy;

	g->enemies = NULL;
	i = 0;
	while (i < g->map.height)
	{
		j = 0;
		while (j < g->map.width)
		{
			if (g->map[i][j] == 'M')
			{
				enemy = malloc(sizeof(t_enemy));
				if (!enemy)
					return ;
				enemy->x = j;
				enemy->y = i;
				enemy->move_counter = 0;
				enemy->next = g->enemies;
				g->enemies = enemy;
			}
			j++;
		}
		i++;
	}
}

void	move_enemies(t_game *g)
{
	t_enemy	*current;
	int		directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

	int dir, new_x, new_y;
	current = g->enemies;
	while (current)
	{
		current->move_counter++;
		if (current->move_counter >= 30) // 30フレームごとに移動
		{
			dir = rand() % 4;
			new_x = current->x + directions[dir][0];
			new_y = current->y + directions[dir][1];
			if (new_x >= 0 && new_x < g->map.width && new_y >= 0
				&& new_y < g->map.height && g->map[new_y][new_x] != '1')
			{
				current->x = new_x;
				current->y = new_y;
			}
			current->move_counter = 0;
		}
		current = current->next;
	}
}

void	draw_enemies(t_game *g)
{
	t_enemy	*current;

	current = g->enemies;
	while (current)
	{
		mlx_put_image_to_window(g->mlx, g->win, g->img_enemy, current->x * TILE,
			current->y * TILE);
		current = current->next;
	}
}

int	check_enemy_collision(t_game *g)
{
	t_enemy *current;

	current = g->enemies;
	while (current)
	{
		if (current->x == g->map.player_pos.x
			&& current->y == g->map.player_pos.y)
		{
			return (1);
		}
		current = current->next;
	}
}