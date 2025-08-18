#include <stdlib.h>
#include <string.h>

char	**load_test_map(void)
{
	char **map;
	map = malloc(6 * sizeof(char *));
	if (!map)
		return (NULL);
	map[0] = strdup("11111");
	map[1] = strdup("1P0C1");
	map[2] = strdup("10001");
	map[3] = strdup("1E001");
	map[4] = strdup("11111");
	map[5] = NULL;
	return (map);
}