#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	ssize_t	bytes_read;
	char	buffer[BUFFER_SIZE + 1];

	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("Failed opening file.");
		return (1);
	}
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	printf("bytes_read %zu\n", bytes_read);
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		printf("%s", buffer);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	if (bytes_read == -1)
	{
		printf("Error reading file.");
		return (1);
	}
	else
	{
		printf("--- EOF --");
	}
	close(fd);
}
