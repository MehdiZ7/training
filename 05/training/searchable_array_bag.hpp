#pragma once
#include "array_bag.hpp"
#include "searchable_bag.hpp"

#include <iostream>

class searchable_array_bag : public array_bag, public searchable_bag
{
	private:

	public:
		searchable_array_bag(void);
		searchable_array_bag(const searchable_array_bag & base);
		~searchable_array_bag(void);
		searchable_array_bag &operator=(const searchable_array_bag & base);
		bool has(int)const;
};
