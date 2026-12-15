#pragma once

#include <string>
#include <iostream>
#include <sstream>

class bigint
{
	private:

		std::string _str;

	public:
		bigint(void);
		~bigint(void);
		bigint(unsigned int nb);
		bigint &operator=(const bigint & base);
		bigint(const bigint & base);

		std::string getStr(void)const;

		bigint operator+(const bigint & nb)const;
		bigint operator+(unsigned int const nb)const;
		bigint &operator+=(const bigint & nb);
		bigint &operator++(void);
		bigint operator++(int);

		bigint operator<<(const bigint & nb)const;
		bigint operator>>(const bigint & nb)const;
		bigint &operator<<=(const bigint & nb);
		bigint &operator>>=(const bigint & nb);

		bigint operator<<(const unsigned int nb)const;
		bigint operator>>(const unsigned int nb)const;
		bigint &operator<<=(const unsigned int nb);
		bigint &operator>>=(const unsigned int nb);

		unsigned int stringToInt(std::string str);
		std::string reverseString(std::string str);
		std::string addition(const bigint & nb1, const bigint & nb2);

		bool operator==(const bigint & n) const;
		bool operator<(const bigint & n)const;
		bool operator!=(const bigint & n)const;
		bool operator<=(const bigint & n)const;
		bool operator>=(const bigint & n)const;
		bool operator>(const bigint & n)const;
};

std::ostream &operator<<(std::ostream & out, const bigint & rhs);
