/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bigint.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mzouhir <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 13:17:06 by mzouhir           #+#    #+#             */
/*   Updated: 2026/04/17 16:00:49 by mzouhir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <iostream>
#include <sstream>
#include <string>

class bigint
{
	public:
		bigint(void);
		~bigint(void);
		bigint(unsigned int nb);
		bigint(bigint const & base);
		bigint &operator=(bigint const & base);

		bigint	operator+(bigint const & rhs)const;
		bigint	operator+(unsigned int const nb)const;
		bigint &operator+=(bigint const & rhs);
		bigint &operator++(void);
		bigint operator++(int);

		bigint operator<<(unsigned int const n)const;
		bigint operator>>(unsigned int const n)const;
		bigint &operator<<=(unsigned int const n);
		bigint &operator>>=(unsigned int const n);

		bigint operator<<(bigint const & n)const;
		bigint operator>>(bigint const & n)const;
		bigint &operator<<=(bigint const & n);
		bigint &operator>>=(bigint const & n);

		bool operator==(bigint const &n)const;
		bool operator!=(bigint const &n)const;
		bool operator<(bigint const & n)const;
		bool operator>(bigint const & n)const;
		bool operator<=(bigint const & n) const;
		bool operator>=(bigint const & n) const;


		std::string	getStr(void)const;

	private:
		std::string _str;
};

std::ostream &operator<<(std::ostream & out, bigint const & rhs);



#endif
