#include "microshell.h"

void	ft_putstr(char *str, char *av)
{
	while (*str)
		write(2, str++, 1);
	if (av)
		while(*av)
			write(2, av++, 1);
	write(2, "\n", 1);
}

void	ft_execution(char **av, int i, int fd_in, char **env)
{
	av[i] = NULL;
	dup2(fd_in, 0);
	close(fd_in);
	execve(av[0], av, env);
	ft_putstr("erreur exec", NULL);
	exit(1);
}

int	main(int ac, char **av, char **env)
{
	int	i;
	int	fd_in;
	int fd[2];
	pid_t pid;
	(void)ac;

	i = 0;
	fd_in = dup(0);
	while (av[i] && av[i + 1])
	{
		av = &av[i + 1];
		i = 0;
		while (av[i] && (strcmp(av[i], "|") && strcmp(av[i], ";")))
			i++;
		if (av[0] && !strcmp(av[0], "cd"))
		{
			if (i != 2)
				ft_putstr("erreur cd", NULL);
			else if (chdir(av[1]) != 0)
				ft_putstr("erreur chdir", NULL);
		}
		else if (i != 0 && (av[i] == NULL || !strcmp(av[i], ";")))
		{
			pid = fork();
			if (pid == 0)
				ft_execution(av, i, fd_in, env);
			close(fd_in);
			while(waitpid(-1, NULL, 0) != -1)
				;
			fd_in = dup(0);
		}
		else if (i !=0 && !strcmp(av[i], "|"))
		{
			pipe(fd);
			pid = fork();
			if (pid == 0)
			{
				dup2(fd[1], 1);
				close(fd[1]);
				close(fd[0]);
				ft_execution(av, i, fd_in, env);
			}
			close(fd_in);
			close(fd[1]);
			fd_in = fd[0];
		}
	}
	close(fd_in);
	return (0);
}
