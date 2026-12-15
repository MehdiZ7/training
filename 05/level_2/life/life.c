#include "life.h"

void	free_map(char **map, int size)
{
	if (!map)
		return ;
	for (int i = 0; i < size; i++)
	{
		if (map[i])
			free(map[i]);
	}
	free(map);
}

int	init_game(t_game *game, char **argv)
{
	game->width = atoi(argv[1]);
	game->height = atoi(argv[2]);
	game->iteration = atoi(argv[3]);
	game->alive = 'O';
	game->dead = ' ';
	game->i = 0;
	game->j = 0;
	game->draw = 0;
	game->map = malloc(sizeof(char *) * (game->height + 1));
	if (!game->map)
		return (-1);
	for (int i = 0; i < game->height; i++)
	{
		game->map[i] = malloc(sizeof(char) * (game->width + 1));
		if (game->map[i] == NULL)
			return (free_map(game->map, game->height), -1);
		for (int j = 0; j < game->width; j++)
		{
			game->map[i][j] = ' ';
		}
	}
	return (0);
}

void	fill_boad(t_game *game)
{
	char buffer;
	int flag;
	while (read(STDIN_FILENO, &buffer, 1) == 1)
	{
		flag = 0;
		switch (buffer)
		{
			case 'w':
			{
				if (game->i > 0)
					game->i--;
				break;
			}
			case 's':
				if (game->i < game->height - 1)
					game->i++;
				break;
			case 'a':
				if (game->j > 0)
					game->j--;
				break;
			case 'd':
				if (game->j < game->width - 1)
					game->j++;
				break;
			case 'x':
				game->draw = !(game->draw);
				break;
			default:
				flag = 1;
				break;
		}
		if (game->draw && flag == 0)
		{
			if (game->i >= 0 && game->i < game->height && game->j >= 0 && game->j < game->width)
				game->map[game->i][game->j] = game->alive;
		}
	}
}

int	count_neighbors(t_game *game, int i, int j)
{
	int	count = 0;
	for (int di = -1; di < 2; di++)
	{
		for (int dj = -1; dj < 2; dj++)
		{
			if (di == 0 && dj == 0)
				continue ;
			int ni = i + di;
			int nj = j + dj;
			if (ni >= 0 && nj >= 0 && ni < game->height && nj < game->width)
				if (game->map[ni][nj] == game->alive)
					count++;
		}
	}
	return (count);
}

int play(t_game *game)
{
	char **temp;
	temp = malloc(sizeof(char *) * (game->height + 1));
	if (!temp)
		return (-1);
	temp[game->height] = NULL;
	for (int i = 0; i < game->height; i++)
	{
		temp[i] = malloc(sizeof(char) * (game->width + 1));
		if (temp[i] == NULL)
			return (free_map(temp, game->height), -1);
	}
	for (int i = 0; i < game->height; i++)
	{
		for (int j = 0; j < game->width; j++)
		{
			int nei = count_neighbors(game, i, j);
			if (game->map[i][j] == game->alive)
			{
				if (nei == 2 || nei == 3)
					temp[i][j] = game->alive;
				else
					temp[i][j] = game->dead;
			}
			else
			{
				if (nei == 3)
					temp[i][j] = game->alive;
				else
					temp[i][j] = game->dead;
			}
		}
	}
	free_map(game->map, game->height);
	game->map = temp;
	return (0);
}

void print_board(t_game *game)
{
	if (!game->map)
		return;
	for (int i = 0; i < game->height; i++)
	{
		for (int j = 0; j < game->width; j++)
		{
			putchar(game->map[i][j]);
		}
		putchar('\n');
	}
}

int main(int ac, char **av)
{
	if (ac != 4)
		return (1);
	t_game game;
	if (init_game(&game, av) == -1)
		return (1);
	fill_boad(&game);
	for (int i = 0; i < game.iteration ; i++)
	{
		if (play(&game) == -1)
			return (free_map(game.map, game.height), 1);
	}
	print_board(&game);
	free_map(game.map, game.height);
	return (0);
}
