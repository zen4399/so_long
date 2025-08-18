#include "so_long.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void	test_valid_map(void)
{
	t_map	map;

	printf("=== Testing Valid Map ===\n");
	parse_map("../maps/valid_map.ber", &map);
	print_map(&map);
	printf("✅ Valid map test passed\n\n");
	free_map(&map);
}

void	test_invalid_map(const char *file, const char *expected_error)
{
	t_map	map;
	pid_t	pid;
	int		status;

	printf("=== Testing Invalid Map: %s ===\n", file);
	printf("Expected error: %s\n", expected_error);
	// エラーテストはforkして子プロセスでテスト
	pid = fork();
	if (pid == 0)
	{
		// 子プロセス: エラーが発生することを期待
		parse_map(file, &map);
		exit(0); // エラーが発生しなかった場合
	}
	else
	{
		// 親プロセス: 子プロセスの終了を待つ
		wait(&status);
		if (WIFEXITED(status) && WEXITSTATUS(status) == EXIT_FAILURE)
		{
			printf("✅ Error correctly detected\n\n");
		}
		else
		{
			printf("❌ Error not detected\n\n");
		}
	}
}

int	main(void)
{
	printf("🧪 Map Parser Test Suite\n");
	printf("========================\n\n");

	// 有効なマップのテスト
	test_valid_map();

	// 無効なマップのテスト
	test_invalid_map("../maps/invalid_rectangular.ber",
		"Map is not rectangular");
	test_invalid_map("../maps/invalid_small.ber", "Map is too small");
	test_invalid_map("../maps/invalid_boundaries.ber",
		"Map boundaries must be walls");
	test_invalid_map("../maps/invalid_characters.ber",
		"Invalid character in map");
	test_invalid_map("../maps/invalid_counts.ber", "Invalid map counts");
	test_invalid_map("../maps/invalid_path.ber", "No valid path from P to E");

	printf("🎉 All tests completed!\n");
	return (0);
}