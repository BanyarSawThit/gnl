#include "get_next_line.h"
#include <stdio.h>

/*
 * @brief	filled the stash with at least \n
 * @param fd	the file descriptor
 * @param stash	the stash that need to be filled
 */
char	*fill_stash(int fd, char *stash)
{
	char	*buffer;
	char	*temp;
	ssize_t	bytes_read;

	if (fd < 0)
		return (NULL);
	buffer = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while (bytes_read > 0 && !ft_strchr(stash, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(buffer);
			free(stash);
			return (NULL);
		}
		if (bytes_read == 0)
			break ;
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
	
	if (!stash)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = (char *)malloc(sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*trim_stash(char *stash)
{
	size_t	i;

	i = 0;
	while (*stash != '\n')
		stash++;
	stash++;
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!stash)
		stash = ft_strdup("");
	stash = fill_stash(fd, stash);
	if (!stash)
		return (NULL);
	printf("gnl stash: %s\n", stash);
	line = extract_line(stash);
	stash = trim_stash(stash);
	return (line);
}

int	main(void)
{
	int		fd;
	char	*stash;
	char	*line;
	char	*line1;

	stash = NULL;
	fd = open("test.txt", O_RDONLY);
	if (fd <= 0)
	{
		printf("Failed opening file.");
		return (1);
	}
	stash = fill_stash(fd, stash);
	line = extract_line(stash);
	printf("%s\n", stash);
	printf("line:\n%s\n", line);
	stash = trim_stash(stash);
	printf("After trim:\n%s\n", stash);
	free(line);

	// line1 = get_next_line(fd);
	// printf("line1%s\n", line1);

	close(fd);
	return (0);
}
// int	main(void)
// {
// 	int		fd;
// 	char	*line;
//
// 	fd = open("test.txt", O_RDONLY);
// 	if (fd <= 0)
// 	{
// 		printf("Failed opening file.");
// 		return (1);
// 	}
// 	line = get_next_line(fd); // Hello\n
// 	line = get_next_line(fd); // World \n
// 	return (0);
// }
