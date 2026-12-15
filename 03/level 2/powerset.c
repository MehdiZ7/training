#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

void	write_subset(int *a_int, int *a_choices, int len)
{
	int	i;
	int first;

	first = 1;
	i = 0;
	while (i < len)
	{
		if (a_choices[i])
		{
			if (!first)
				printf(" ");
			printf("%d", a_int[i]);
			first = 0;
		}
		i++;
	}
}

void find_subsets(int *a_int, int *a_choices, int len, int result, int sum, int i)
{
	if (i == len)
	{
		if (sum == result)
		{
			write_subset(a_int, a_choices, len);
			printf("\n");
		}
		return ;
	}
	a_choices[i] = 0;
	find_subsets(a_int, a_choices, len, result, sum, i + 1);
	a_choices[i] = 1;
	find_subsets(a_int, a_choices, len, result, sum + a_int[i], i + 1);
}

int	main(int ac, char *av[])
{
	int	*a_int;
	int	*a_choices;
	int	i;
	int	len;

	if (ac < 2)
		return (1);
	len = ac - 2;
	i = 2;
	a_int = malloc(sizeof(int) * len);
	a_choices = malloc(sizeof(int) * len);
	if (!a_int || !a_choices)
		return (1);
	while (av[i])
	{
		a_int[i - 2] = atoi(av[i]);
		i++;
	}
	find_subsets(a_int, a_choices, len, atoi(av[1]), 0, 0);
	free(a_int);
	free(a_choices);
	return (0);
}
