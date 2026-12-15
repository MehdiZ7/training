/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bigint.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 13:17:00 by mzouhir           #+#    #+#             */
/*   Updated: 2026/05/26 14:26:58 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bigint.hpp"

bigint::bigint(void)
{
	this->_str = "0";
}

bigint::~bigint(void)
{}

bigint::bigint(unsigned int nb)
{
	std::stringstream ss;
	ss << nb;
	this->_str = ss.str();
}

bigint &bigint::operator=(bigint const & base)
{
	if (this != &base)
	{
		this->_str = base.getStr();
	}
	return (*this);
}

bigint::bigint(bigint const & base)
{
	*this = base;
}

std::string bigint::getStr(void) const
{
	return (this->_str);
}

std::string	reverseStr(std::string const & str)
{
	std::string rev;

	for (int i = str.length(); i > 0; i--)
	{
		rev.push_back(str[i - 1]);
	}
	return (rev);
}

std::string addition(bigint const & nb1, bigint const & nb2)
{
	std::string str1 = reverseStr(nb1.getStr());
	std::string str2 = reverseStr(nb2.getStr());
	std::string result;
	size_t	len1 = str1.length();
	size_t len2 = str2.length();

	if (len1 > len2)
	{
		int diff = len1 - len2;
		while (diff > 0)
		{
			str2.push_back('0');
			diff--;
		}
	}
	else if (len2 > len1)
	{
		int diff = len2 - len1;
		while (diff > 0)
		{
			str1.push_back('0');
			diff--;
		}
	}
	int carry = 0;
	int digit1;
	int digit2;
	size_t len = str1.length();
	for ( size_t i = 0; i < len ; i++)
	{
		digit1 = str1[i] - '0';
		digit2 = str2[i] - '0';
		int	res = digit1 + digit2 + carry;
		carry = res / 10;
		result.push_back((res % 10 ) + '0');
	}
	if (carry != 0)
		result.push_back(carry +'0');
	return (reverseStr(result));
}

bigint bigint::operator+(unsigned int const nb)const
{
	bigint tmp(*this);
	tmp._str.clear();
	std::string result = addition(*this, bigint(nb));
	tmp._str = result;
	return (tmp);
}

bigint	bigint::operator+(bigint const & rhs)const
{
	bigint	tmp(rhs);
	tmp._str.clear();
	std::string result = addition(*this, rhs);
	tmp._str = result;
	return (tmp);
}

bigint	&bigint::operator+=(bigint const & rhs)
{
	*this = *this + rhs;
	return (*this);
}

bigint &bigint::operator++(void)
{
	*this = *this + bigint(1);
	return (*this);
}

bigint bigint::operator++(int)
{
	bigint tmp = *this;
	*this = bigint(1) + *this;
	return (tmp);
}

bigint bigint::operator<<(unsigned int const n) const
{
	bigint tmp = *this;
	tmp._str.insert(tmp._str.end(), n, '0');
	return (tmp);
}

bigint bigint::operator>>(unsigned int const n) const
{
	bigint tmp = *this;
	if (n >= tmp._str.length())
		tmp._str = "0";
	else
	{
		tmp._str.erase(tmp._str.length() - n, n);
	}
	return (tmp);
}

bigint &bigint::operator<<=(unsigned int const n)
{
	*this = *this << n;
	return (*this);
}

bigint &bigint::operator>>=(unsigned int const n)
{
	*this = *this >> n;
	return (*this);
}

unsigned int stringToInt(std::string str)
{
	std::stringstream ss(str);
	unsigned int res;
	ss >> res;
	return (res);
}

bigint bigint::operator<<(bigint const & base)const
{
	bigint tmp = *this;
	int nb = stringToInt(base.getStr());
	tmp = tmp << nb;
	return (tmp);
}

bigint bigint::operator>>(bigint const & base)const
{
	bigint tmp = *this;
	tmp = tmp >> stringToInt(base.getStr());
	return (tmp);
}

bigint &bigint::operator<<=(bigint const & base)
{
	*this = *this << stringToInt(base.getStr());
	return (*this);
}

bigint &bigint::operator>>=(bigint const & base)
{
	*this = *this >> stringToInt(base.getStr());
	return (*this);
}

bool bigint::operator==(bigint const & n )const
{
	if (this->getStr() == n.getStr())
		return (true);
	return (false);
}

bool bigint::operator!=(bigint const & n) const
{
	return (!(*this == n));
}

bool bigint::operator<(bigint const & n) const
{
	std::string str1 = this->getStr();
	std::string str2 = n.getStr();
	size_t len1 = str1.length();
	size_t len2 = str2.length();

	if (len1 != len2)
		return (len1 < len2);
	else
		return (str1 < str2);
}

bool bigint::operator>(bigint const & n ) const
{
	return (!(*this < n));
}

bool bigint::operator<=(bigint const & n) const
{
	return ((*this < n) || (*this == n));
}

bool bigint::operator>=(bigint const & n) const
{
	return ((*this > n) || (*this == n));
}

std::ostream &operator<<(std::ostream & out, bigint const & rhs)
{
	out << rhs.getStr();
	return (out);
}



