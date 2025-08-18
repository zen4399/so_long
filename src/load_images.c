#include "so_long.h"

static void	*load_image(void *mlx, const char *path)
{
	void	*img;
	int		width;
	int		height;

	img = mlx_xpm_file_to_image(mlx, (char *)path, &width, &height);
	if (!img)
		error_exit("Failed to load image");
	if (width != TILE || height != TILE)
	{
		mlx_destroy_image(mlx, img);
		error_exit("Invalid image size");
	}
	return (img);
}

static void	*load_image_optional(void *mlx, const char *path)
{
	void	*img;
	int		width;
	int		height;

	img = mlx_xpm_file_to_image(mlx, (char *)path, &width, &height);
	if (!img)
		return (NULL);
	if (width != TILE || height != TILE)
	{
		mlx_destroy_image(mlx, img);
		return (NULL);
	}
	return (img);
}

void	load_all_images(t_game *g)
{
	g->img_wall = load_image(g->mlx, "textures/wall.xpm");
	g->img_space = load_image(g->mlx, "textures/space.xpm");
	g->img_col = load_image(g->mlx, "textures/item.xpm");
	g->img_exit = load_image(g->mlx, "textures/exit.xpm");
	g->img_player = load_image(g->mlx, "textures/player.xpm");
	g->img_floor = load_image(g->mlx, "textures/floor.xpm");
#ifdef BONUS
	g->img_enemy = load_image_optional(g->mlx, "textures/enemy.xpm");
	g->img_player2 = load_image_optional(g->mlx, "textures/player2.xpm");
#endif
}

void	destroy_images(t_game *g)
{
	if (g->img_wall)
		mlx_destroy_image(g->mlx, g->img_wall);
	if (g->img_space)
		mlx_destroy_image(g->mlx, g->img_space);
	if (g->img_col)
		mlx_destroy_image(g->mlx, g->img_col);
	if (g->img_exit)
		mlx_destroy_image(g->mlx, g->img_exit);
	if (g->img_player)
		mlx_destroy_image(g->mlx, g->img_player);
	if (g->img_floor)
		mlx_destroy_image(g->mlx, g->img_floor);
	if (g->img_enemy)
		mlx_destroy_image(g->mlx, g->img_enemy);
	if (g->img_player2)
		mlx_destroy_image(g->mlx, g->img_player2);
}
