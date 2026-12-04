#include "get_next_line.h"
#include <stdio.h>

char	*strjoin(char	*old_text, char *buffer, ssize_t bytes_read)
{
	char	*new_text;
	size_t	old_len;
	size_t	i;

	old_len = 0;
	if (old_text)
		old_len = ft_strlen(old_text);
	new_text = (char *)malloc(sizeof(char) * (old_len + bytes_read + 1));
	if (!new_text)
	{
		free(old_text);
		return (NULL);
	}
	i = 0;
	while (i < old_len)
	{
		new_text[i] = old_text[i];
		i++;
	}
	i = 0;
	while(i < (size_t)bytes_read)
	{
		new_text[old_len + i] = buffer[i];
		i++;
	}
	new_text[old_len + i] = '\0';
	free(old_text);
	return (new_text);
}

char	*get_txt(int fd)
{
	char	*txt;
	char	buffer[BUFFER_SIZE + 1];
	ssize_t	bytes_read;

	txt = NULL;
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	while(bytes_read > 0)
	{
		txt = strjoin(txt, buffer, bytes_read);
		if (!txt)
			return (NULL);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	if (bytes_read == -1)
	{
		free(txt);
		return(NULL);
	}
	return (txt);
}

int	main(void)
{
	int		fd;
	char	*txt;

	fd = open("test.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("Failed opening file.");
		return (1);
	}
	txt = get_txt(fd);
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