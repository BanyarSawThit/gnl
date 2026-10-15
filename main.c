#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

int	main(void)
{
	int		i;
	int		fd;
	char	*line;

	fd = open("big_no_nl.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("Failed opening file.");
		return (1);
	}
	i = 1;
	while ((line = get_next_line(fd)))
	{
		printf("[%d]: %s", i, line);
		i++;
		free(line);
	}
	close(fd);
	return (0);
}
