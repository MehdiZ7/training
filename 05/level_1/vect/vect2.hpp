#pragma once

#include <iostream>

class vect2
{
	public:
		vect2(void);
		vect2(int x, int y);
		vect2(vect2 const & base );
		vect2 &operator=(vect2 const & base);
		~vect2(void);

		int operator[](int index) const;
		int &operator[](int index);

		vect2 &operator++();
		vect2 operator++(int);
		vect2 &operator--();
		vect2 operator--(int);

		vect2 operator-()const;
		vect2 operator*(int num)const;
		vect2 &operator*=(int num);

		vect2 &operator+=(vect2 const & base);
		vect2 &operator-=(vect2 const & base);
		vect2 &operator*=(vect2 const & base);

		vect2 operator+(vect2 const & base)const;
		vect2 operator-(vect2 const & base)const;
		vect2 operator*(vect2 const & base)const;

		bool operator==(vect2 const & base)const;
		bool operator!=(vect2 const & base)const;



	private:
		int	_x;
		int _y;

};

std::ostream &operator<<(std::ostream & out, vect2 const & rhs);

vect2 operator*(int num, vect2 const & base);

