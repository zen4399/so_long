/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 03:22:49 by izen              #+#    #+#             */
/*   Updated: 2025/07/15 16:25:02 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "get_next_line.h"
# include "libft.h"
# include <stdio.h>
# ifndef TEST_MODE
#  include <mlx.h>
# endif
# include <stdbool.h>
# include <stdint.h>

# define TILE 64
# define WALL '1'
# define EMPTY '0'
# define COLLECTIBLE 'C'
# define EXIT 'E'
# define PLAYER 'P'
# define KEY_ESC 65307
# define INVALID_POS -1

typedef struct s_pos
{
	int				x;
	int				y;
}					t_pos;

typedef struct s_rect
{
	int				x;
	int				y;
	int				width;
	int				height;
}					t_rect;

typedef struct s_map
{
	char			**grid;
	int				width;
	int				height;
	int				cnt_player;
	int				cnt_exit;
	int				cnt_col;
	int				collected;
	t_pos			player_pos;
}					t_map;

typedef struct s_enemy
{
	int				x;
	int				y;
	int				move_counter;
	struct s_enemy	*next;
}					t_enemy;

# ifndef TEST_MODE
typedef struct s_game
{
	void			*mlx;
	void			*win;
	t_map			map;
	int				move_count;
	void			*img;
	char			*img_data;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
	int				window_width;
	int				window_height;
	void			*img_wall;
	void			*img_space;
	void			*img_col;
	void			*img_exit;
	void			*img_player;
	void			*img_floor;
	void			*img_enemy;
	int				game_over;
	int				game_won;
	t_enemy			*enemies;
}					t_game;
# endif

// Memory allocation functions
char				**alloc_grid(int height, int width);
bool				**alloc_bool_grid(int height, int width);

// Map initialization and utility functions
void				init_map(t_map *m);
void				init_map_counts(t_map *m);
void				print_map(t_map *m);
void				free_map(t_map *map);
void				error_exit(const char *msg);

// Map parsing and validation functions
void				parse_map(const char *path, t_map *map);
void				check_and_fill_row(t_map *m, int row, const char *line);
void				check_boundaries(t_map *m);
bool				is_path_valid(t_map *m);

# ifndef TEST_MODE
// Game functions (MLX dependent)
bool				check_unreachable(t_map *m, bool **vis);

// Graphics functions
void				init_graphics(t_game *g);
void				destroy_graphics(t_game *g);
void				draw_wall(t_game *g, int x, int y);
void				draw_space(t_game *g, int x, int y);
void				draw_collectible(t_game *g, int x, int y);
void				draw_exit(t_game *g, int x, int y);
void				draw_player(t_game *g, int x, int y);

void				render_map(t_game *g);
void				move_player(t_game *g, int dx, int dy);
int					handle_key(int key, t_game *g);
void				put_image_by_char(t_game *g, char c, int x, int y);
char                            **load_test_map(void);
void                            init_enemies(t_game *g);
void                            move_enemies(t_game *g);
void                            draw_enemies(t_game *g);
int                                     check_enemy_collision(t_game *g);
void                            free_enemies(t_enemy *en);
int                                     game_loop(t_game *g);
# endif

void				destroy_images(t_game *g);
void				load_all_images(t_game *g);

#endif
