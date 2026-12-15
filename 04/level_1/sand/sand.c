#define _POSIX_C_SOURCE 199309L

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <signal.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>

void	handle_alarm(int sig)
{

}

int sandbox(void (*f)(void), unsigned int timeout, bool verbose)
{
	struct sigaction	sa;
	pid_t				pid;
	int					status;

	sa.sa_handler = handle_alarm;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGALRM, &sa, NULL);
	pid = fork();
	if (pid < 0)
		return (-1);
	if (pid == 0)
	{
		f();
		exit(0);
	}
	alarm(timeout);
	if (waitpid(pid, &status, 0) == -1 && errno == EINTR)
	{
		kill(pid, SIGKILL);
		waitpid(pid, NULL, 0);
		if (verbose)
			printf("Bad function: timed out after %d seconds\n", timeout);
		return (0);
	}
	alarm(0);
	if (WIFEXITED(status))
	{
		if (WEXITSTATUS(status) == 0)
		{
			if (verbose)
				printf("Nice function!\n");
			return (1);
		}
		else
		{
			if (verbose)
				printf("Bad function: exited with code %d\n", WEXITSTATUS(status));
			return (0);
		}
	}
	if (WIFSIGNALED(status))
	{
		if (verbose)
			printf("Bad function: %s\n", strsignal(WTERMSIG(status)));
		return (0);
	}
	return (-1);
}

void nice_function(void)
{
	// Esta función no hace nada malo
	return;
}

void bad_function_exit_code(void)
{
	// Esta función termina con código de error
	exit(1);
}

void bad_function_segfault(void)
{
	// Esta función causa segmentation fault
	int *ptr = NULL;
	*ptr = 42;
}

void bad_function_timeout(void)
{
	// Esta función nunca termina
	while (1)
	{
	}
}

void bad_function_abort(void)
{
	// Esta función llama abort()
	abort();
}

int main()
{
	int result;

	printf("Testing nice function:\n");
	result = sandbox(nice_function, 5, true);
	printf("Result: %d\n\n", result); // Esperado: 1

	printf("Testing bad function (segfault):\n");
	result = sandbox(bad_function_segfault, 5, true);
	printf("Result: %d\n\n", result); // Esperado: 0

	printf("Testing bad function (timeout):\n");
	result = sandbox(bad_function_timeout, 2, true);
	printf("Result: %d\n\n", result); // Esperado: 0

	return 0;
}
