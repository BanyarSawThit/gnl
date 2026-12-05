#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
	int		fd;
	char	buffer[BUFFER_SIZE + 1];
	ssize_t	bytes_read;

	fd = open("test.txt", O_RDONLY);
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	printf("bytes_read: %zu\n", bytes_read);
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		printf("%s", buffer);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	close(fd);
	return (0);
}
/*
ccw test0.c && ./a.out
bytes_read: 17
hello
world
12345%
*/