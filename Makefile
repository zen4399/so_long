NAME = so_long
SRCS = src/main.c src/render.c src/handle_key.c src/load_test_map.c \
	src/load_images.c src/map_alloc.c src/map_utils.c src/map_parser.c \
	src/map_validate.c src/graphics.c gnl/get_next_line.c gnl/get_next_line_utils.c
OBJS = $(SRCS:.c=.o)
SRCS_BONUS = $(SRCS) src/enemy_bonus.c src/game_over_bonus.c
OBJS_BONUS = $(SRCS_BONUS:.c=.o)
CC = cc
CFLAGS = -Wall -Wextra -Werror -g -Iinclude -Ignl -Iminilibx-linux -Ilibft
MLX = -Lminilibx-linux -lmlx -lXext -lX11 -lm
LIBFT = -Llibft -lft

all: libft $(NAME)

libft:
	make -C libft

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(MLX) $(LIBFT)

bonus: CFLAGS += -DBONUS
bonus: libft $(OBJS_BONUS)
	$(CC) $(CFLAGS) $(OBJS_BONUS) -o $(NAME) $(MLX) $(LIBFT)

clean:
	rm -f $(OBJS) $(OBJS_BONUS)
	make -C libft clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean

re: fclean all

.PHONY: all clean fclean re libft bonus
