#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h> // change this to <stdlib.h>

typedef struct json
{
	enum
	{
		MAP,
		INTEGER,
		STRING
	} type;
	union
	{
		struct
		{
			struct pair *data;
			size_t size;
		} map;
		int integer;
		char *string;
	};
} json;

typedef struct pair
{
	char *key;
	json value;
} pair;

void free_json(json j);
int argo(json *dst, FILE *stream);

int peek(FILE *stream)
{
	int c = getc(stream);
	ungetc(c, stream);
	return c;
}

void unexpected(FILE *stream)
{
	if (peek(stream) != EOF)
		printf("unexpected token '%c'\n", peek(stream));
	else
		printf("unexpected end of input\n");
}

int accept(FILE *stream, char c)
{
	if (peek(stream) == c)
	{
		(void)getc(stream);
		return 1;
	}
	return 0;
}

int expect(FILE *stream, char c)
{
	if (accept(stream, c))
		return 1;
	unexpected(stream);
	return 0;
}

void free_json(json j)
{
	switch (j.type)
	{
	case MAP:
		for (size_t i = 0; i < j.map.size; i++)
		{
			free(j.map.data[i].key);
			free_json(j.map.data[i].value);
		}
		free(j.map.data);
		break;
	case STRING:
		free(j.string);
		break;
	default:
		break;
	}
}

void serialize(json j)
{
	switch (j.type)
	{
	case INTEGER:
		printf("%d", j.integer);
		break;
	case STRING:
		putchar('"');
		for (int i = 0; j.string[i]; i++)
		{
			if (j.string[i] == '\\' || j.string[i] == '"')
				putchar('\\');
			putchar(j.string[i]);
		}
		putchar('"');
		break;
	case MAP:
		putchar('{');
		for (size_t i = 0; i < j.map.size; i++)
		{
			if (i != 0)
				putchar(',');
			serialize((json){.type = STRING, .string = j.map.data[i].key});
			putchar(':');
			serialize(j.map.data[i].value);
		}
		putchar('}');
		break;
	}
}

int parse_string(char **dst, FILE *stream)
{
	int len;
	int c;

	len = 0;
	*dst = NULL;
	accept(stream, '"');
	while (1)
	{
		c = getc(stream);
		if (c == '"')
			break;
		if (c == '\\')
			c = getc(stream);
		if (c == EOF)
			return (unexpected(stream), free(*dst), -1);
		*dst = realloc(*dst, len + 1);
		(*dst)[len] = c;
		len += 1;
	}
	*dst = realloc(*dst, len + 1);
	(*dst)[len] = '\0';
	return (1);
}

int parse_map(json *dst, FILE *stream)
{
	int c;

	dst->type = MAP;
	accept(stream, '{');
	dst->map.data = NULL;
	dst->map.size = 0;
	c = peek(stream);
	if (c == '}')
	{
		accept(stream, c);
		return (1);
	}
	while (1)
	{
		dst->map.data = realloc(dst->map.data, ((dst->map.size + 1) * sizeof(pair)));
		if (!dst->map.data)
			return (-1);
		if (parse_string(&dst->map.data[dst->map.size].key, stream) == -1)
			return (-1);
		if (!expect(stream, ':'))
			return (-1);
		if (argo(&dst->map.data[dst->map.size].value, stream) == -1)
			return (-1);
		dst->map.size++;
		c = getc(stream);
		if (c == '}')
			return (1);
		if (c == ',')
			continue ;
		else
			return (unexpected(stream), -1);
	}
}

int argo(json *dst, FILE *stream)
{
	int c;
	size_t len;

	len = 0;
	c = peek(stream);
	if (c == EOF)
		return (unexpected(stream), -1);
	if (isdigit(c) || c == '-')
	{
		dst->type = INTEGER;
		if (fscanf(stream, "%d", &dst->integer) != 1)
			return (-1);
		return (1);
	}
	else if (c == '"')
	{
		dst->type = STRING;
		dst->string = NULL;
		return (parse_string(&dst->string, stream));
	}
	else if (c == '{')
	{
		dst->type = MAP;
		return (parse_map(dst, stream));
	}
	else
		return (unexpected(stream), -1);
}

int main(int argc, char **argv)
{
	if (argc != 2)
		return 1;
	char *filename = argv[1];
	FILE *stream = fopen(filename, "r");
	json file;
	if (argo(&file, stream) != 1)
	{
		free_json(file);
		return 1;
	}
	serialize(file);
	printf("\n");
}
