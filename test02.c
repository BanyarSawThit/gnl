#include "get_next_line.h"
#include <stdio.h>

/*
	* filled the stash with at least one \n
*/
char	*fill_stash(int fd, char *stash)
{
	char	*buffer;
	char	*temp;
	ssize_t	bytes_read;

	// if (ft_strchr(stash, '\n'))
	// 	return (stash);
	buffer = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	bytes_read = 1;
	while (bytes_read > 0 && !ft_strchr(stash, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(stash, buffer);
		free(stash);
		stash = temp;
	}
	free(buffer);
	return (stash);
}

char	*extract_line(char *stash)
{
	char	*line;
	size_t	i;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	line = (char *)malloc(sizeof(char) * (i + 1));
	line[i] = '\0';
	while(i--)
		line[i] = stash[i];
	return (line);
}

char	*trim_stash(char *stash)
{
	return (stash);
}
 
char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	
	if (!stash)
		stash = ft_strdup("");
	stash = fill_stash(fd, stash);
	line = extract_line(stash);
	// stash = trim_stash(stash);
	return (line);
}

int	main(void)
{
	int		fd;
	char	*line;
	
	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("Failed opening file.");
		return (1);
	}
	if (fd >= 0)
	{
		line = get_next_line(fd);
		printf("line: %s\n", line);
		line = get_next_line(fd);
		printf("line: %s\n", line);
	}
	close(fd);
	return (0);
}