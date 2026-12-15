#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <stdlib.h>

float distance(int i, int j, float *x, float *y)
{
	float	dist;
	float 	dx;
	float	dy;

	dx = x[i] - x[j];
	dy = y[i] - y[j];
	dist = sqrt(dx * dx + dy * dy);
	return (dist);
}

void	solve(int current, int count, float dist, float *ans, int *visited, float *x, float *y, int n)
{
	float	total;
	int		i;

	i = 0;
	if (dist >= *ans)
		return ;
	if (count == n)
	{
		total = dist + distance(current, 0, x, y);
		if (total <= *ans)
			*ans = total;
		return ;
	}
	while (i < n)
	{
		if (visited[i] == 0)
		{
			visited[i] = 1;
			solve(i, count + 1, dist + distance(current, i, x, y), ans, visited, x, y, n);
			visited[i] = 0;
		}
		i++;
	}
}

int	main(int ac, char **av)
{
	float	x[11];
	float	y[11];
	int		n;
	int		i;
	float	ans;
	int		visited[11];

	(void)ac;
	(void)av;
	n = 0;
	while (fscanf(stdin, "%f, %f", &x[n], &y[n]) == 2)
		n++;
	i = 0;
	while (i < n)
		visited[i++] = 0;
	visited[0] = 1;
	ans = INFINITY;
	solve(0, 1, 0.0, &ans, visited, x, y, n);
	printf("%.2f\n", ans);
	return (0);
}
