#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

void	print_solution(int *position, int n)
{
	int	i;
	int	first;

	i = 0;
	first = 1;
	while (i < n)
	{
		if (!first)
			fprintf(stdout, " ");
		fprintf(stdout, "%d", position[i]);
		first = 0;
		i++;
	}
	fprintf(stdout, "\n");
}

int	is_safe(int *position, int row, int col)
{
	int	i;

	i = 0;
	while (i < col)
	{
		if (position[i] == row)
			return (0);
		if (position[i] - i == row - col)
			return (0);
		if (position[i] + i == row + col)
			return (0);
		i++;
	}
	return (1);
}

void	solve(int *position, int n, int col)
{
	int	row;

	row = 0;
	if (n == col)
	{
		print_solution(position, n);
		return ;
	}
	while (row < n)
	{
		if (is_safe(position, row, col))
		{
			position[col] = row;
			solve(position, n, col + 1);
		}
		row++;
	}
}

int	main(int ac, char **av)
{
	int	n;
	int	position[100];

	if (ac < 2)
		return (1);
	n = atoi(av[1]);
	solve(position, n, 0);
	return (0);
}
