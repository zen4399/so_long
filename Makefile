NAME = so_long
SRCS = src/main.c src/render.c src/handle_key.c \
       src/load_images.c src/map_alloc.c src/map_utils.c src/map_parser.c \
       src/map_validate.c src/graphics.c src/enemy_bonus.c src/game_loop.c \
       gnl/get_next_line.c gnl/get_next_line_utils.c
OBJS = $(SRCS:.c=.o)
CC = cc
CFLAGS = -Wall -Wextra -Werror -g -Iinclude -Ignl -Iminilibx-linux -Ilibft
MLX = -Lminilibx-linux -lmlx -lXext -lX11 -lm
LIBFT = -Llibft -lft

all: libft minilibx $(NAME)

libft:
	make -C libft

minilibx:
	make -C minilibx-linux

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(MLX) $(LIBFT)

clean:
	rm -f $(OBJS)
	make -C libft clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean

re: fclean all

.PHONY: all clean fclean re libft minilibx
