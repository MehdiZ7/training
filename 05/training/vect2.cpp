#include "vect2.hpp"

vect2::vect2() : _x(0), _y(0)
{}

vect2::~vect2()
{}

vect2::vect2(int x, int y) : _x(x), _y(y)
{}

vect2::vect2(const vect2 & base) : _x(base._x), _y(base._y)
{}

vect2 &vect2::operator=(const vect2 & base)
{
	if (this != &base)
	{
		this->_x = base._x;
		this->_y = base._y;
	}
	return (*this);
}

int vect2::operator[](int index)const
{
	if (index == 0)
		return (this->_x);
	else
		return (this->_y);
}

int &vect2::operator[](int index)
{
	if (index == 0)
		return (this->_x);
	else
		return (this->_y);
}

vect2 &vect2::operator+=(int num)
{
	this->_x += num;
	this->_y += num;
	return (*this);
}

vect2 &vect2::operator+=(const vect2 & base)
{
	this->_x += base._x;
	this->_y += base._y;
	return (*this);
}

vect2 &vect2::operator-=(int num)
{
	this->_x -= num;
	this->_y -= num;
	return (*this);
}

vect2 &vect2::operator-=(const vect2 & base)
{
	this->_x -= base[0];
	this->_y -= base[1];
	return (*this);
}

vect2 &vect2::operator*=(int num)
{
	this->_x *= num;
	this->_y *= num;
	return (*this);
}

vect2 &vect2::operator*=(const vect2 & base)
{
	this->_x *= base[0];
	this->_y *= base[1];
	return (*this);
}

vect2 vect2::operator+(int num)const
{
	vect2 tmp(*this);
	tmp += num;
	return (tmp);
}

vect2 vect2::operator+(const vect2 & base)const
{
	vect2 tmp(*this);
	tmp += base;
	return (tmp);
}

vect2 vect2::operator-(int num)const
{
	vect2 tmp(*this);
	tmp -= num;
	return (tmp);
}

vect2 vect2::operator-(const vect2 & base)const
{
	vect2 tmp(*this);
	tmp -= base;
	return (tmp);
}

vect2 vect2::operator*(int num)const
{
	vect2 tmp(*this);
	tmp *= num;
	return (tmp);
}

vect2 vect2::operator*(const vect2 & base)const
{
	vect2 tmp(*this);
	tmp *= base;
	return (tmp);
}

vect2 &vect2::operator++()
{
	*this = *this + 1;
	return (*this);
}

vect2 vect2::operator++(int)
{
	vect2 tmp(*this);
	*this = *this + 1;
	return (tmp);
}

vect2 &vect2::operator--()
{
	*this = *this - 1;
	return (*this);
}

vect2 vect2::operator--(int)
{
	vect2 tmp(*this);
	--(*this);
	return (tmp);
}

bool vect2::operator==(const vect2 & base)const
{
	if (this->_x == base._x && this->_y == base._y)
		return (true);
	return (false);
}

bool vect2::operator!=(const vect2 & base)const
{
	return (!(*this == base));
}

vect2 vect2::operator-()const
{
	vect2 tmp(*this);
	tmp._x = -tmp._x;
	tmp._y = -tmp._y;
	return (tmp);
}

vect2 operator*(int num, const vect2 & base)
{
	return (base * num);
}

std::ostream &operator<<(std::ostream & out, const vect2 & v)
{
	out << "{" << v[0] << ", " << v[1] << "}";
	return (out);
}
