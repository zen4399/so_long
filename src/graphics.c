#include "so_long.h"

// Color definitions
#define BLACK 0x000000
#define WHITE 0xFFFFFF
#define RED 0xFF0000
#define GREEN 0x00FF00
#define BLUE 0x0000FF
#define YELLOW 0xFFFF00
#define BROWN 0x8B4513
#define GRAY 0x808080
#define DARK_GRAY 0x404040

static void	put_pixel(t_game *g, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= g->window_width || y < 0 || y >= g->window_height)
		return ;
	dst = g->img_data + (y * g->line_length + x * (g->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

static void	draw_rectangle(t_game *g, t_rect rect, int color)
{
	int	x;
	int	y;

	y = rect.y;
	while (y < rect.y + rect.height)
	{
		x = rect.x;
		while (x < rect.x + rect.width)
		{
			put_pixel(g, x, y, color);
			x++;
		}
		y++;
	}
}

static void	draw_border(t_game *g, t_rect rect, int color, int thickness)
{
	t_rect	border;

	// Top border
	border = (t_rect){rect.x, rect.y, rect.width, thickness};
	draw_rectangle(g, border, color);
	// Bottom border
	border = (t_rect){rect.x, rect.y + rect.height - thickness, rect.width,
		thickness};
	draw_rectangle(g, border, color);
	// Left border
	border = (t_rect){rect.x, rect.y, thickness, rect.height};
	draw_rectangle(g, border, color);
	// Right border
	border = (t_rect){rect.x + rect.width - thickness, rect.y, thickness,
		rect.height};
	draw_rectangle(g, border, color);
}

void	draw_wall(t_game *g, int x, int y)
{
	t_rect	tile;

	tile = (t_rect){x * TILE, y * TILE, TILE, TILE};
	draw_rectangle(g, tile, GRAY);
	draw_border(g, tile, DARK_GRAY, 2);
}

void	draw_space(t_game *g, int x, int y)
{
	t_rect	tile;

	tile = (t_rect){x * TILE, y * TILE, TILE, TILE};
	draw_rectangle(g, tile, BLACK);
}

void	draw_collectible(t_game *g, int x, int y)
{
	t_rect	tile;
	t_rect	item;

	tile = (t_rect){x * TILE, y * TILE, TILE, TILE};
	draw_rectangle(g, tile, BLACK);
	// Draw a yellow circle (simplified as a centered square)
	item = (t_rect){x * TILE + TILE / 4, y * TILE + TILE / 4, TILE / 2, TILE
		/ 2};
	draw_rectangle(g, item, YELLOW);
	draw_border(g, item, RED, 1);
}

void	draw_exit(t_game *g, int x, int y)
{
	t_rect	tile;
	t_rect	door;

	tile = (t_rect){x * TILE, y * TILE, TILE, TILE};
	draw_rectangle(g, tile, BLACK);
	// Draw a green door
	door = (t_rect){x * TILE + TILE / 8, y * TILE + TILE / 8, TILE * 3 / 4, TILE
		* 3 / 4};
	draw_rectangle(g, door, GREEN);
	draw_border(g, door, DARK_GRAY, 2);
}

void	draw_player(t_game *g, int x, int y)
{
	t_rect	tile;
	t_rect	player;

	tile = (t_rect){x * TILE, y * TILE, TILE, TILE};
	draw_rectangle(g, tile, BLACK);
	// Draw a blue player (simplified as a centered square)
	player = (t_rect){x * TILE + TILE / 4, y * TILE + TILE / 4, TILE / 2, TILE
		/ 2};
	draw_rectangle(g, player, BLUE);
	draw_border(g, player, WHITE, 1);
}

void	init_graphics(t_game *g)
{
	g->img = mlx_new_image(g->mlx, g->window_width, g->window_height);
	if (!g->img)
		error_exit("Failed to create image");
	g->img_data = mlx_get_data_addr(g->img, &g->bits_per_pixel, &g->line_length,
			&g->endian);
	if (!g->img_data)
		error_exit("Failed to get image data");
}

void	destroy_graphics(t_game *g)
{
	if (g->img)
		mlx_destroy_image(g->mlx, g->img);
}
