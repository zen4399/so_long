#include "so_long.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void	test_init_map(void)
{
	t_map	map;

	printf("Testing init_map...\n");
	init_map(&map);
	assert(map.cnt_player == 0);
	assert(map.cnt_exit == 0);
	assert(map.cnt_col == 0);
	assert(map.grid == NULL);
	assert(map.height == 0);
	assert(map.width == 0);
	assert(map.player_pos.x == INVALID_POS);
	assert(map.player_pos.y == INVALID_POS);
	printf("✅ init_map test passed\n");
}

void	test_alloc_grid(void)
{
	char	**grid;

	printf("Testing alloc_grid...\n");
	grid = alloc_grid(3, 5);
	assert(grid != NULL);
	assert(grid[0] != NULL);
	assert(grid[1] != NULL);
	assert(grid[2] != NULL);
	// テストデータを書き込み
	strcpy(grid[0], "11111");
	strcpy(grid[1], "1P0C1");
	strcpy(grid[2], "11E11");
	assert(strcmp(grid[0], "11111") == 0);
	assert(strcmp(grid[1], "1P0C1") == 0);
	assert(strcmp(grid[2], "11E11") == 0);
	// メモリ解放
	for (int i = 0; i < 3; i++)
	{
		free(grid[i]);
	}
	free(grid);
	printf("✅ alloc_grid test passed\n");
}

void	test_alloc_bool_grid(void)
{
	bool	**grid;

	printf("Testing alloc_bool_grid...\n");
	grid = alloc_bool_grid(3, 5);
	assert(grid != NULL);
	assert(grid[0] != NULL);
	assert(grid[1] != NULL);
	assert(grid[2] != NULL);
	// 初期値がfalseであることを確認
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 5; j++)
		{
			assert(grid[i][j] == false);
		}
	}
	// 値を設定してテスト
	grid[1][2] = true;
	assert(grid[1][2] == true);
	assert(grid[0][0] == false);
	// メモリ解放
	for (int i = 0; i < 3; i++)
	{
		free(grid[i]);
	}
	free(grid);
	printf("✅ alloc_bool_grid test passed\n");
}

void	test_specific_map(void)
{
	t_map	map;

	printf("Testing specific map validation...\n");
	parse_map("../maps/valid_map.ber", &map);
	// 具体的な値をテスト
	assert(map.cnt_player == 1);
	assert(map.cnt_exit == 1);
	assert(map.cnt_col >= 1);
	assert(map.player_pos.x >= 0);
	assert(map.player_pos.y >= 0);
	assert(map.grid[map.player_pos.y][map.player_pos.x] == 'P');
	printf("Map details:\n");
	printf("  Size: %dx%d\n", map.width, map.height);
	printf("  Player at: (%d, %d)\n", map.player_pos.x, map.player_pos.y);
	printf("  Counts - P:%d, E:%d, C:%d\n", map.cnt_player, map.cnt_exit,
		map.cnt_col);
	printf("✅ Specific map test passed\n");
	free_map(&map);
}

void	test_path_validation(void)
{
	t_map	map;
	bool	result;

	printf("Testing path validation...\n");
	parse_map("../maps/valid_map.ber", &map);
	result = is_path_valid(&map);
	assert(result == true);
	printf("✅ Path validation test passed\n");
	free_map(&map);
}

int	main(void)
{
	printf("🔬 Detailed Map Parser Tests\n");
	printf("=============================\n\n");
	test_init_map();
	printf("\n");
	test_alloc_grid();
	printf("\n");
	test_alloc_bool_grid();
	printf("\n");
	test_specific_map();
	printf("\n");
	test_path_validation();
	printf("\n");
	printf("🎉 All detailed tests passed!\n");
	return (0);
}
