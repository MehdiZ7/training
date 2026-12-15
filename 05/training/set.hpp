#pragma once

#include "searchable_bag.hpp"

class set
{
	private:

		searchable_bag &bag;
		set(void);
		set(const set & base);
		set &operator=(const set & base);

	public:

		~set(void);
		set(searchable_bag &bag);
		bool has(int value)const;
		void print()const;
		void insert(int value);
		void insert (int *tab, int size);
		void clear(void);
		const searchable_bag& get_bag(void);

};
