#ifndef BSQ
#define BSQ

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct s_map
{
	char **grid;
	int height;
	int width;

}t_map;

typedef struct s_element
{
	int n_lines;
	char empty;
	char full;
	char obstacle;

}t_element;

typedef struct s_square
{
	int size;
	int i;
	int j;
}t_square;

int execute_bsq(FILE *file);
int convert_file(char *name);

#endif
