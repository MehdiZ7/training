#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <stdio.h>

int picoshell(char **cmd[])
{
	int fd[2];
	int i;
	int fd_in;
	pid_t pid;
	int	status;
	int	last_status;

	last_status = 0;
	i = 0;
	fd_in = 0;
	if (!cmd)
		return (1);
	while (cmd[i])
	{
		if (cmd[i + 1])
		{
			if (pipe(fd) < 0)
				return (1);
		}
		pid = fork();
		if (pid < 0)
			return (close(fd[0]), close(fd[1]), 1);
		if (pid == 0)
		{
			dup2(fd_in, 0);
			if (fd_in != 0)
				close(fd_in);
			if (cmd[i + 1])
			{
				dup2(fd[1], 1);
				close(fd[1]);
				close(fd[0]);
			}
			execvp(cmd[i][0], cmd[i]);
			exit(1);
		}
		else
		{
			if (fd_in != 0)
				close(fd_in);
			if (cmd[i + 1])
			{
				fd_in = fd[0];
				close(fd[1]);
			}
		}
		i++;
	}
	if (fd_in != 0)
		close(fd_in);
	while (wait(&status) > 0)
		{
			if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
				last_status = WEXITSTATUS(status);
		}
	return (last_status);
}
/*
int main(void)
{
	char *cmd1[] = {"/bin/ls", NULL};
	char *cmd2[] = {"/usr/bin/grep", "picoshell", NULL};
	char **cmds[] = {cmd1, cmd2, NULL};

	int result = picoshell(cmds);
	printf("picoshell returned %d\n", result);

	return 0;
}
*/
int main(void)
{
	// On prépare les arguments pour chaque commande
	char *ls_args[] = {"ls", NULL};
	char *grep_args[] = {"grep", ".c", NULL};
	char *wc_args[] = {"wc", "-l", NULL};

	// On crée le tableau de commandes (le fameux char **cmd[])
	// C'est un tableau de pointeurs vers les tableaux d'arguments ci-dessus
	char **commands[] = {
		ls_args,
		grep_args,
		wc_args,
		NULL // Toujours terminer par NULL !
	};

	printf("Exécution du pipeline : ls | grep .c | wc -l\n");
	printf("Résultat : ");
	fflush(stdout); // On force l'affichage du printf avant que les enfants ne parlent

	if (picoshell(commands) != 0)
	{
		fprintf(stderr, "Erreur lors de l'exécution du picoshell\n");
		return (1);
	}

	return (0);
}
