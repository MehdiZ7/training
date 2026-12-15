
#ifndef LIFE
#define LIFE

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

typedef struct s_game
{
	int width;
	int height;
	int iteration;
	char alive;
	char dead;
	int i;
	int j;
	int draw;
	char **map;
} t_game;



#endif
