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
	ssize_t	bytes_read;

	if (fd < 0)
		return (NULL);
	if (!stash)
		stash = "";
	buffer = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while (bytes_read > 0 && (!stash || !ft_strchr(stash, '\n')))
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
		stash = ft_strjoin(stash, buffer);
		if (!stash)
		{
			free(buffer);
			return (NULL);
		}
	}
	free(buffer);
	return (stash);
}

char	*extract_line(char *stash)
{
	size_t	i;
	
	if (!stash)
		return (NULL);
	i = 0;
	while (stash[i] != '\n')
		i++;
	return (&(stash[i]));
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = fill_stash(fd, stash);
	if (!stash)
		return (NULL);
	printf("tp in gnl:\n%s\n", stash);
	line = extract_line(stash);
	// stash = trim_line(stash);
	// return (line);

	return (stash);
}

int	main(void)
{
	int		fd;
	char	*stash;
	char	*line;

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
