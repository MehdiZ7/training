#ifndef LIFE
#define LIFE

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

typedef struct s_game
{
	char **map;
	int height;
	int width;
	int i;
	int j;
	int iteration;
	int draw;
	char alive;
	char dead;

}t_game;

#endif
