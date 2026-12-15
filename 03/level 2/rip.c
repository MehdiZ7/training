#include <unistd.h>
#include <stdio.h>

int	count_fix(char *str)
{
	int	open_need;
	int close_rem;
	int	i;

	open_need = 0;
	close_rem = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == '(')
			open_need++;
		else if (str[i] == ')')
		{
			if (open_need)
				open_need--;
			else
				close_rem++;
		}
	i++;
	}
	return (open_need + close_rem);
}

void	solve(char *str, int must_fix, int fixed, int i)
{
	char	c;
	if (must_fix == fixed)
	{
		if (!count_fix(str))
			puts(str);
		return ;
	}
	while (str[i])
	{
		if (str[i] == '(' || str[i] == ')')
		{
			c = str[i];
			str[i] = ' ';
			solve(str, must_fix, fixed + 1, i + 1);
			str[i] = c;
		}
		i++;
	}
}

int	main(int ac, char **av)
{
	int must_fixed;

	if (ac < 2 )
		return (1);
	must_fixed = count_fix(av[1]);
	solve(av[1], must_fixed, 0, 0);
	return (0);
}
