#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

void	error_exit(const char *msg)
{
	write(STDERR_FILENO, "Error\n", 6);
	perror(msg);
	exit(EXIT_FAILURE);
}

int main(void)
{
	int fd;
	fd = open("non_exitstent_file.txt", O_RDONLY);
	if(fd < 0)
	{
		error_exit("Failed to open file");
	}
	close(fd);
	return 0;
}