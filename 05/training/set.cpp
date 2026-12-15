#include "set.hpp"

set::set(searchable_bag & s_bag) : bag(s_bag)
{}

set::~set(void)
{}

bool set::has(int value)const
{
	return (bag.has(value));
}

void set::print(void)const
{
	return (bag.print());
}

void set::insert(int value)
{
	if (!bag.has(value))
		bag.insert(value);
}

void set::insert(int *tab, int size)
{
	for (int i = 0; i < size; ++i)
	{
		if (!bag.has(tab[i]))
			bag.insert(tab[i]);
	}
}

void set::clear(void)
{
	return (bag.clear());
}

const searchable_bag& set::get_bag(void)
{
	return (this->bag);
}
