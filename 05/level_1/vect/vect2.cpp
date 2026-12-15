#include "vect2.hpp"

vect2::vect2(void) : _x(0), _y(0)
{}

vect2::vect2(int x, int y) : _x(x), _y(y)
{}

vect2::~vect2(void)
{}

vect2::vect2(vect2 const & base) : _x(base._x), _y(base._y)
{}

vect2 &vect2::operator=(vect2 const &base)
{
	if (this != &base)
	{
		this->_x = base._x;
		this->_y = base._y;
	}
	return (*this);
}

int	vect2::operator[](int index)const
{
	if (index == 0)
		return (this->_x);
	return (this->_y);
}

int &vect2::operator[](int index)
{
	if (index == 0)
		return (this->_x);
	return (this->_y);
}

std::ostream &operator<<(std::ostream & out, vect2 const &base)
{
	out << '{' << base[0] << ", " << base[1] << '}';
	return (out);
}

vect2 &vect2::operator++()
{
	this->_x++;
	this->_y++;
	return (*this);
}

vect2 vect2::operator++(int)
{
	vect2 base(*this);
	this->_x++;
	this->_y++;
	return (base);
}

vect2 &vect2::operator--()
{
	this->_x--;
	this->_y--;
	return (*this);
}

vect2 vect2::operator--(int)
{
	vect2 base(*this);
	this->_x--;
	this->_y--;
	return (base);
}

vect2 vect2::operator-()const
{
	vect2 base(*this);
	base[0] = -(*this)[0];
	base[1] = -(*this)[1];
	return (base);
}

vect2 vect2::operator*(int num)const
{
	vect2 base(*this);

	base[0] *= num;
	base[1] *= num;
	return (base);
}

vect2 &vect2::operator*=(int num)
{
	this->_x *= num;
	this->_y *= num;
	return (*this);
}

vect2 &vect2::operator+=(vect2 const & base)
{
	this->_x += base._x;
	this->_y += base._y;
	return (*this);
}

vect2 &vect2::operator-=(vect2 const & base)
{
	this->_x -= base._x;
	this->_y -= base._y;
	return (*this);
}

vect2 &vect2::operator*=(vect2 const & base)
{
	this->_x *= base._x;
	this->_y *= base._y;
	return (*this);
}

vect2 vect2::operator+(vect2 const & base)const
{
	vect2 result(*this);
	result._x += base._x;
	result._y += base._y;
	return (result);
}

vect2 vect2::operator-(vect2 const & base)const
{
	vect2 result(*this);
	result._x -= base._x;
	result._y -= base._y;
	return (result);
}

vect2 vect2::operator*(vect2 const & base)const
{
	vect2 result(*this);
	result._x *= base._x;
	result._y *= base._y;
	return (result);
}

bool vect2::operator==(vect2 const & base)const
{
	if (this->_x == base._x && this->_y == base._y)
		return (true);
	return (false);
}

bool vect2::operator!=(vect2 const & base)const
{
	return (!(*this == base));
}

vect2 operator*(int num, vect2 const & base)
{
	return (base * num);
}
