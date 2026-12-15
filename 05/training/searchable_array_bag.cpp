#include "searchable_array_bag.hpp"

searchable_array_bag::searchable_array_bag(void)
{}

searchable_array_bag::~searchable_array_bag(void)
{}

searchable_array_bag::searchable_array_bag(const searchable_array_bag & base) : array_bag(base)
{}

searchable_array_bag &searchable_array_bag::operator=(const searchable_array_bag & base)
{
	if (this != &base)
	{
		array_bag::operator=(base);
	}
	return (*this);
}

bool searchable_array_bag::has(int value)const
{
	for (int i = 0; i < this->size; ++i)
	{
		if (this->data[i] == value)
			return (true);
	}
	return (false);
}
