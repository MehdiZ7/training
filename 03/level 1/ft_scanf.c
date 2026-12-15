/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_scanf.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 13:52:50 by mzouhir           #+#    #+#             */
/*   Updated: 2026/01/05 15:35:05 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <stdio.h>
#include <ctype.h>

int match_space(FILE *f)
{
	int	c;

	c = fgetc(f);
	while (c != EOF && isspace(c))
		c = fgetc(f);
	if (c != EOF)
		ungetc(c, f);
	else
		return (-1);
	return (1);
}

int match_char(FILE *f, char c)
{
	int	r;

	r = fgetc(f);
	if (r == EOF)
		return (-1);
	if ((char)r == c)
		return (1);
	ungetc(r, f);
	return (0);
}

int scan_char(FILE *f, va_list ap)
{
	int		c;
	char	*p;

	c = fgetc(f);
	if (c == EOF)
		return (-1);
	p = va_arg(ap, char *);
	*p = (char)c;
	return (1);
}

int scan_int(FILE *f, va_list ap)
{
	int		res;
	int		*p;
	int		c;
	int		sign;
	int		ok;

	ok = 0;
	res = 0;
	sign = 1;
	c = fgetc(f);
	if (c == EOF)
		return (-1);
	if ((char)c == '-' || (char)c == '+')
	{
		if ((char)c == '-')
			sign *= -1;
		c = fgetc(f);
	}
	while (c != EOF && isdigit(c))
	{
		res = res * 10 + c - '0';
		ok = 1;
		c = fgetc(f);
	}
	if (c != EOF)
		ungetc(c, f);
	if (!ok)
		return (-1);
	p = va_arg(ap, int *);
	*p = res * sign;
	return (1);
}

int	scan_string(FILE *f, va_list ap)
{
	int		c;
	char	*p;

	p = va_arg(ap, char *);
	c = fgetc(f);
	if (c == EOF)
		return (-1);
	while (c != EOF && !isspace(c))
	{
		*p = (char)c;
		p++;
		c = fgetc(f);
	}
	if (c != EOF)
		ungetc(c, f);
	*p = '\0';
	return (1);
}


int	match_conv(FILE *f, const char **format, va_list ap)
{
	switch (**format)
	{
		case 'c':
			return scan_char(f, ap);
		case 'd':
			match_space(f);
			return scan_int(f, ap);
		case 's':
			match_space(f);
			return scan_string(f, ap);
		case EOF:
			return -1;
		default:
			return -1;
	}
}

int ft_vfscanf(FILE *f, const char *format, va_list ap)
{
	int nconv = 0;

	int c = fgetc(f);
	if (c == EOF)
		return EOF;
	ungetc(c, f);

	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (match_conv(f, &format, ap) != 1)
				break;
			else
				nconv++;
		}
		else if (isspace(*format))
		{
			if (match_space(f) == -1)
				break;
		}
		else if (match_char(f, *format) != 1)
			break;
		format++;
	}

	if (ferror(f))
		return EOF;
	return nconv;
}


int ft_scanf(const char *format, ...)
{
	va_list	ap;

	if (!format)
		return (-1);
	va_start(ap, format);
	int ret = ft_vfscanf(stdin, format, ap);
	va_end(ap);
	return ret;
}

int main(void)
{
	int a;
	char c, s[100];
	// Test 1: scanf normal
	printf("Test: %%d %%c %%s\n");
	int ret = ft_scanf("%d %c %s", &a, &c, s);
	printf("ret=%d, a=%d, c='%c', s='%s'\n", ret, a, c, s);
	return (0);
}
