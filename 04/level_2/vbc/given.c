// This file is given at the exam

#include <stdio.h>
#include <malloc.h>
#include <ctype.h>


typedef struct node
{
	enum
	{
		ADD,
		MULTI,
		VAL
	} type;
	int val;
	struct node *l;
	struct node *r;
} node;

node	*parse_sum(char **s);

node *new_node(node n)
{
	node *ret = calloc(1, sizeof(n));
	if (!ret)
		return (NULL);
	*ret = n;
	return (ret);
}

void destroy_tree(node *n)
{
	if (!n)
		return;
	if (n->type != VAL)
	{
		destroy_tree(n->l);
		destroy_tree(n->r);
	}
	free(n);
}

void unexpected(char c)
{
	if (c)
		printf("Unexpected token '%c'\n", c);
	else
		printf("Unexpected end of file\n");
}

int accept(char **s, char c)
{
	(void)c;
	if (**s)
	{
		(*s)++;
		return (1);
	}
	return (0);
}
// modification de expect en rajoutant la verification S == c
int expect(char **s, char c)
{
	if (**s == c)
	{
		accept(s, c);
		return (1);
	}
	unexpected(**s);
	return (0);
}
//ensemble des fonctions code
node	*parse_factor(char **s)
{
	node	*ret;
	node	tmp;

	if (isdigit(**s))
	{
		tmp.l = NULL;
		tmp.r = NULL;
		tmp.type = VAL;
		tmp.val = **s - '0';
		ret = new_node(tmp);
		accept(s, **s);
	}
	else if (**s == '(')
	{
		accept(s, **s);
		ret = parse_sum(s);
		if (!expect(s, ')'))
			return (destroy_tree(ret), NULL);
	}
	else
		return (unexpected(**s), NULL);
	return (ret);
}

node	*parse_term(char **s)
{
	node	*left;
	node	*right;
	node	tmp;

	left = parse_factor(s);
	while (**s == '*')
	{
		accept(s, **s);
		right = parse_factor(s);
		if (!right)
			return (destroy_tree(left), NULL);
		tmp.type = MULTI;
		tmp.l = left;
		tmp.r = right;
		left = new_node(tmp);
	}
	return (left);
}

node	*parse_sum(char **s)
{
	node	*left;
	node	*right;
	node	tmp;

	left = parse_term(s);
	while (**s == '+')
	{
		accept(s, **s);
		right = parse_term(s);
		if (!right)
			return (destroy_tree(left), NULL);
		tmp.type = ADD;
		tmp.l = left;
		tmp.r = right;
		left = new_node(tmp);
	}
	return (left);
}

node	*parse_expr(char *s)
{
	node	*ret;
	char	*str;

	str = s;
	ret = parse_sum(&str);

	if (*str)
	{
		unexpected(*str);
		destroy_tree(ret);
		return (NULL);
	}
	return (ret);
}
//fin  des fonctions codees

int	eval_tree(node *tree)
{
	switch (tree->type)
	{
	case ADD:
		return (eval_tree(tree->l) + eval_tree(tree->r));
	case MULTI:
		return (eval_tree(tree->l) * eval_tree(tree->r));
	case VAL:
		return (tree->val);
	}
}

int main(int argc, char **argv)
{
	if (argc != 2)
		return (1);
	node *tree = parse_expr(argv[1]);
	if (!tree)
		return (1);
	printf("%d\n", eval_tree(tree));
	destroy_tree(tree);
}
