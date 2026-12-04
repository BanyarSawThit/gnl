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
		bytes_read = read(fd, buffer, BUFFER_SIZE);
	}
	return (txt);
}

int	main(void)
{
	int		fd;
	char	*txt;

	fd = open("test.txt", O_RDONLY);

	txt = get_txt(fd);

	printf("%s\n", txt);
	
	close(fd);
	return (0);
}