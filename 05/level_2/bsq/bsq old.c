#include "bsq.h"


int	init_elements(FILE *file, t_elements *elements)
{
	int	ret;

	ret = fscanf(file, "%d %c %c %c", &(elements->n_lines), &(elements->empty),
		&(elements->obstacle), &(elements->full));
	if (ret != 4)
		return (-1);
	if (elements->n_lines <= 0)
		return (-1);
	if (elements->empty == elements->full || elements->empty == elements->obstacle ||
		elements->obstacle == elements->full)
		return (-1);
	if (elements->empty < 32 || elements->empty > 126)
		return (-1);
	if (elements->full < 32 || elements->full > 126)
		return (-1);
	if (elements->obstacle < 32 || elements->obstacle > 126)
		return (-1);
	return (0);
}

char *ft_substr(char *str, int start, int len)
{
	char *res;
	int	i;
	int	j;

	res = malloc(sizeof(char) * (len + 1));
	if (!res)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		if (i >= start && j < len)
		{
			res[j] = str[i];
			j++;
		}
		i++;
	}
	res[j] = '\0';
	return (res);
}

void	free_map(char **map)
{
	int	i;

	if (!map)
		return;
	i = 0;
	while (map[i])
	{
		if (map[i])
			free(map[i]);
		i++;
	}
	free(map);
}

void	print_map(char **map)
{
	int	i;

	i = 0;
	while (map[i])
	{
		fprintf(stdout, "%s\n", map[i]);
		i++;
	}
	fprintf(stdout, "\n");
}

int	element_control(char **map, char c1, char c2)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != c1 && map[i][j] != c2)
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}

int	init_map(FILE *file, t_map *map, t_elements *element)
{
	char *line;
	size_t len;

	map->height = element->n_lines;
	map->grid = malloc(sizeof(char *) * (map->height + 1));
	if (!map->grid)
		return (-1);
	map->grid[map->height] = NULL;
	line = NULL;
	len = 0;
	if (getline(&line, &len, file) == -1)
	{
		free_map(map->grid);
		return (-1);
	}
	for (int i = 0; i < map->height; i++)
	{
		int read = getline(&line, &len, file);
		if (read == -1)
		{
			free(line);
			free_map(map->grid);
			return (-1);
		}
		if (line[read - 1] == '\n')
			read--;
		else
		{
			free(line);
			free_map(map->grid);
			return (-1);
		}
		map->grid[i] = ft_substr(line, 0, read);
		if (!map->grid[i])
		{
			free(line);
			free_map(map->grid);
			return (-1);
		}
		if (i == 0)
			map->width = read;
		else
		{
			if (map->width != read)
			{
				free(line);
				free_map(map->grid);
				return (-1);
			}
		}
	}
	if (element_control(map->grid, element->empty, element->obstacle) == -1)
	{
		free(line);
		free_map(map->grid);
		return (-1);
	}
	free(line);
	return (0);
}

int	find_min(int n1, int n2, int n3)
{
	int min;

	min = n1;
	if (n2 < n1)
		min = n2;
	if (n3 < n2)
		min = n3;
	return (min);
}

void	find_big_square(t_map *map, t_square *square, t_elements *element)
{
	int **matrix;

	matrix = malloc(sizeof(int *) * map->height);
	if (!matrix)
		return;
	for (int i = 0; i < map->height; i++)
	{
		matrix[i] = malloc(sizeof(int) * map->width);
		if (!matrix[i])
		{
			for (int k = 0; k < i; k++)
				free(matrix[k]);
			free(matrix);
			return;
		}
	}

	for (int i = 0; i < map->height; i++)
	{
		for (int j = 0; j < map->width; j++)
		{
			if (map->grid[i][j] == element->obstacle)
				matrix[i][j] = 0;
			else if (i == 0 || j == 0)
				matrix[i][j] = 1;
			else
			{
				int min = find_min(matrix[i - 1][j], matrix[i - 1][j - 1], matrix[i][j - 1]);
				matrix[i][j] = min + 1;
			}
			if (matrix[i][j] > square->size)
			{
				square->size = matrix[i][j];
				square->i = i - matrix[i][j] + 1;
				square->j = j - matrix[i][j] + 1;
			}
		}
	}

	for (int i = 0; i < map->height; i++)
		free(matrix[i]);
	free(matrix);
}

void	print_filled_square(t_map *map, t_square *square, t_elements *element)
{
	for (int i = square->i; i < square->i + square->size; i++)
	{
		for (int j = square->j ; j < square->j + square->size; j++)
		{
			if (i < map->height && j < map->width)
				map->grid[i][j] = element->full;
		}
	}
	for (int i = 0; i < map->height; i++)
	{
		fprintf(stdout, "%s\n", map->grid[i]);
	}
}

int execute_bsq(FILE *file)
{
	t_elements element;
	t_square square;
	t_map map;
	if (init_elements(file, &element) == -1)
		return (-1);
	if (init_map(file, &map, &element) == -1)
		return (-1);
	square.size = 0;
	square.i = 0;
	square.j = 0;
	find_big_square(&map, &square, &element);
	print_filled_square(&map, &square, &element);
	free_map(map.grid);
	return (0);
}

int convert_file(char *name)
{
	FILE *file;
	file = fopen(name, "r");
	if (!file)
		return (-1);
	int ret = 0;
	ret = execute_bsq(file);
	fclose(file);
	return (ret);
}
