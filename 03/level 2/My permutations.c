#include <stdio.h>

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}


void	ft_swap(char *c1, char *c2)
{
	char tmp;

	tmp = *c1;
	*c1 = *c2;
	*c2 = tmp;
}

char	*sort_arg(char *str)
{
	int	i;
	int	j;

	i = 0;
	while (str[i])
	{
		j = i + 1;
		while (str[j])
		{
			if (str[i] > str[j])
				ft_swap(&str[i], &str[j]);
			j++;
		}
		i++;
	}
	return (str);
}

void	reverse_string(char *str, int start, int end)
{

	while (start < end)
	{
		ft_swap(&str[start], &str[end]);
		start++;
		end--;
	}
}

int	permutation(char *str, int len)
{
	int	i;
	int	j;

	i = len - 2;
	while (i >= 0 && str[i] >= str[i + 1])
		i--;
	if (i < 0)
		return (0);
	j = len - 1;
	while (str[j] <= str[i])
		j--;
	ft_swap(&str[i], &str[j]);
	reverse_string(str, i + 1, len - 1);
	return (1);
}

int main(int ac, char **av)
{
	char	*str;
	int		len;

	(void)ac;
	str = sort_arg(av[1]);
	len = ft_strlen(str);
	puts(str);
	while (permutation(str, len))
		puts(str);
	return (0);
}
