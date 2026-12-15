#include "bigint.hpp"

bigint::bigint(void)
{
	this->_str = "0";
}
bigint::bigint(unsigned int nb)
{
	std::stringstream ss;
	ss << nb;

	this->_str = ss.str();
}


bigint::~bigint(void)
{}

bigint &bigint::operator=(const bigint & base)
{
	if (this != &base)
	{
		this->_str = base._str;
	}
	return (*this);
}

bigint::bigint(const bigint & base)
{
	*this = base;
}

std::string bigint::getStr(void)const
{
	return (this->_str);
}


unsigned int bigint::stringToInt(std::string str)
{
	std::stringstream ss(str);
	unsigned int res ;
	ss >> res;
	return res;
}

std::string bigint::reverseString(std::string str)
{
	std::string res;
	for (size_t i = str.length(); i > 0; --i)
	{
		res.push_back(str[i-1]);
	}
	return (res);
}

std::string bigint::addition(const bigint & nb1, const bigint & nb2)
{
	std::string str1;
	std::string str2;
	std::string result;

	str1 = this->reverseString(nb1.getStr());
	str2 = this->reverseString(nb2.getStr());
	if (str1.length() != str2.length())
	{
		if (str1.length() < str2.length())
		{
			while (str1.length() != str2.length())
			{
				str1.push_back('0');
			}
		}
		else
		{
			while (str1.length() != str2.length())
			{
				str2.push_back('0');
			}
		}
	}
	int carry = 0;
	int digit1;
	int digit2;
	for (size_t i = 0; i < str1.length(); ++i)
	{
		digit1 = str1[i] - '0';
		digit2 = str2[i] - '0';
		int res = digit1 + digit2 + carry;
		carry = res / 10;
		result.push_back((res % 10 ) + '0');
	}
	if (carry != 0)
		result.push_back(carry + '0');
	return (this->reverseString(result));
}

bigint bigint::operator+(const bigint & nb)const
{
	bigint tmp;
	tmp._str = tmp.addition(*this, nb);
	return (tmp);
}

bigint bigint::operator+(const unsigned int nb)const
{
	bigint tmp;
	tmp._str = tmp.addition(*this, bigint(nb));
	return (tmp);
}

bigint &bigint::operator+=(const bigint & nb)
{
	*this = *this + nb;
	return (*this);
}

bigint &bigint::operator++(void)
{
	*this = *this + bigint(1);
	return (*this);
}

bigint bigint::operator++(int)
{
	bigint tmp(*this);
	*this = *this + bigint(1);
	return (tmp);
}

bigint bigint::operator<<(unsigned int nb)const
{
	bigint tmp(*this);
	tmp._str.insert(tmp._str.end(), nb, '0');
	return (tmp);
}

bigint bigint::operator>>(unsigned int nb)const
{
	bigint tmp(*this);
	if (nb >= tmp._str.length())
		tmp._str = '0';
	else
		tmp._str.erase(tmp._str.length() - nb, nb);
	return (tmp);
}

bigint &bigint::operator<<=(unsigned int nb)
{
	*this = *this << nb;
	return (*this);
}

bigint &bigint::operator>>=(unsigned int nb)
{
	*this = *this >> nb;
	return (*this);
}

bigint bigint::operator<<(const bigint & n)const
{
	bigint tmp(*this);
	tmp = tmp << tmp.stringToInt(n.getStr());
	return (tmp);
}

bigint bigint::operator>>(const bigint & n)const
{
	bigint tmp(*this);
	tmp = tmp >> tmp.stringToInt(n.getStr());
	return (tmp);
}

bigint &bigint::operator<<=(const bigint & n)
{
	*this = *this << this->stringToInt(n.getStr());
	return (*this);
}

bigint &bigint::operator>>=(const bigint & n)
{
	*this = *this >> this->stringToInt(n.getStr());
	return (*this);
}

std::ostream &operator<<(std::ostream & out, const bigint & rhs)
{
	out << rhs.getStr();
	return (out);
}

bool bigint::operator<(const bigint & n)const
{
	if (this->_str.length() != n._str.length())
		return (this->_str.length() < n._str.length());
	else
		return (this->_str < n._str);
}

bool bigint::operator==(const bigint & n)const
{
	return (this->_str == n.getStr());
}

bool bigint::operator!=(const bigint & n)const
{
	return (!(*this == n));
}

bool bigint::operator<=(const bigint & n)const
{
	return ( *this == n || *this < n);
}

bool bigint::operator>(const bigint & n)const
{
	return (n < *this);
}

bool bigint::operator>=(const bigint & n)const
{
	return (*this == n || *this > n);
}
