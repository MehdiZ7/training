#include "bsq.h"

int main(int ac, char **av)
{
	if (ac == 1)
	{
		if (execute_bsq(stdin) == -1)
			fprintf(stderr, "map error\n");
	}
	else if (ac == 2)
	{
		if (convert_file(av[1]) == -1)
			fprintf(stderr, "map error\n");
	}
	else
	{
		for (int i = 1; i < ac; i++)
		{
			if (convert_file(av[i]) == -1)
				fprintf(stderr, "map error\n");
			if (i < ac - 1)
				fprintf(stdout, "\n");
		}
	}
	return (0);
}
