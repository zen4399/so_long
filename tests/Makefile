NAME_BASIC = test_is_path_valid
NAME_DETAILED = test_detailed

CC = cc
CFLAGS = -Wall -Wextra -Werror -g -DTEST_MODE
INCLUDES = -I../include -I../libft -I../gnl

# ライブラリ
LIBFT = ../libft/libft.a

# ソースファイル
PARSER_SRCS = ../src/map_parser.c \
	../src/map_utils.c \
	../src/map_alloc.c \
	../src/map_validate.c

GNL_SRCS = ../gnl/get_next_line.c \
	../gnl/get_next_line_utils.c

# テストファイル
TEST_BASIC = test_is_path_valid.c
TEST_DETAILED = test_detailed.c

.PHONY: all basic detailed clean fclean re debug

all: basic detailed

basic: $(NAME_BASIC)

detailed: $(NAME_DETAILED)

$(NAME_BASIC): $(TEST_BASIC) $(PARSER_SRCS) $(GNL_SRCS) $(LIBFT)
	$(CC) $(CFLAGS) $(INCLUDES) $(TEST_BASIC) $(PARSER_SRCS) $(GNL_SRCS) $(LIBFT) -o $(NAME_BASIC)

$(NAME_DETAILED): $(TEST_DETAILED) $(PARSER_SRCS) $(GNL_SRCS) $(LIBFT)
	$(CC) $(CFLAGS) $(INCLUDES) $(TEST_DETAILED) $(PARSER_SRCS) $(GNL_SRCS) $(LIBFT) -o $(NAME_DETAILED)

test: all
	@echo "Running basic tests..."
	./$(NAME_BASIC)
	@echo ""
	@echo "Running detailed tests..."
	./$(NAME_DETAILED)

debug:
	@echo "PARSER_SRCS: $(PARSER_SRCS)"
	@echo "GNL_SRCS: $(GNL_SRCS)"
	@echo "LIBFT: $(LIBFT)"

clean:
	rm -f $(NAME_BASIC) $(NAME_DETAILED)

fclean: clean

re: fclean all
