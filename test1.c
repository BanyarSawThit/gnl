#include "get_next_line.h"
#include <stdio.h>

char	*strjoin(char *old_txt, char *buffer, ssize_t bytes_read)
{
	char	*new_txt;
	size_t	old_len;
	size_t	i;

	old_len = 0;
	if (old_len)
		old_len = ft_strlen(old_txt);
	printf("old_len %zu\n", old_len);
	new_txt = (char *)malloc(sizeof(char) * (old_len + bytes_read + 1));
	if (!new_txt)
	{
		free(old_txt);
		return (NULL);
	}
	i = 0;
	while (i < old_len)
	{
		new_txt[i] = old_txt[i];
		i++;
	}
	i = 0;
	while (i < (size_t)bytes_read)
	{
		new_txt[old_len + i] = buffer[i];
		i++;
	}
	new_txt[bytes_read + old_len] = '\0';
	free(old_txt);
	return (new_txt);
}

char	*get_text(int fd)
{
	char	*txt;
	char	buffer[BUFFER_SIZE + 1];
	ssize_t	bytes_read;

	txt = NULL;
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		txt = strjoin(txt, buffer, bytes_read);
		if (!txt)
			return (NULL);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	if (bytes_read == -1)
	{
		free(txt);
		return (NULL);
	}
	return (txt);
}

int	main(void)
{
	/*
		I'm trying to get text from the test.txt files
		then returned.
	*/
	int		fd;
	char	*txt;

	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("Failed opening file.");
		return (1);
	}
	txt = get_text(fd);
	if (txt)
	{
		printf("%s\n", txt);
		free(txt);
	}
	else
		printf("Failed reading file.");
	close(fd);
	return (0);
}
