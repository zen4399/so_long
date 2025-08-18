#include "mlx.h"

int main(void)
{
	void *mlx;
	void *win;

	mlx = mlx_init();
	if(!mlx)
	{
		return 1; // Initialization failed
	}
	win = mlx_new_window(mlx, 400, 300, "MinilibX Test");
	if(!win)
	{ return 1;}

	mlx_pixel_put(mlx, win, 200, 150, 0x00FF00);

	mlx_string_put(mlx, win, 10, 0, 0xFFFFFF,"Hello, MinilibX!");
	mlx_loop(mlx);

	return 0;
}