#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>

void	ft_putstr(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		write(1, &line[i], 1);
		i++;
	}
}

char *ft_strdup(char *str)
{
	int len;
	int i;
	char *ret;

	len = 0;
	i = 0;
	while (str[len])
		len++;
	ret = malloc(sizeof(char) * (len + 1));
	if (!ret)
		return (NULL);
	while (str[i])
	{
		ret[i] = str[i];
		i++;
	}
	ret[i] = '\0';
	return (ret);
}

char *get_next_line(int fd)
{
	static char buffer[128];
	static char line[100000];
	static int r = 0;
	static int x = 0;
	int i;

	i = 0;
	if (fd < 0)
		return (NULL);
	if (r < 0)
		return (NULL);
	while (1)
	{
		if (x >= r)
		{
			r = read(fd, buffer, 128);
			if (r <= 0)
				break;
			x = 0;
		}
		line[i++] = buffer[x++];
		if (buffer[x - 1] == '\n')
			break;
	}
	line[i] = '\0';
	if (i == 0)
		return (NULL);
	return (ft_strdup(line));
}

int ft_popen(const char *file, char *const argv[], char type)
{
	int fd[2];
	pid_t pid;

	if (!*file || !argv || !argv[0] || (type != 'r' && type != 'w'))
		return (-1);
	if (pipe(fd) < 0)
		return (-1);
	pid = fork();
	if (pid < 0)
		return (-1);
	if (pid == 0)
	{
		if (type == 'r')
		{
			dup2(fd[1], 1);
			close(fd[0]);
			close(fd[1]);
			execvp(file, argv);
			exit(1);
		}
		if (type == 'w')
		{
			dup2(fd[0], 0);
			close(fd[0]);
			close(fd[1]);
			execvp(file, argv);
			exit(1);
		}
	}
	if (type == 'w')
	{
		close(fd[0]);
		return(fd[1]);
	}
	else
	{
		close(fd[1]);
		return(fd[0]);
	}
}

int main()
{
	int fd;
//	char *line;

	fd = ft_popen("grep", (char *const[]){"grep", "bonjour", NULL}, 'w');
	/*while ((line = get_next_line(fd)))
		ft_putstr(line);*/
	write(fd, "bonjour le monde\n", 17);
	write(fd, "cette ligne sera ignoree\n", 25);
	write(fd, "re-bonjour ici !\n", 17);
	close(fd);
	return (0);
}
