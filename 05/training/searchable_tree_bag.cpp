#include "searchable_tree_bag.hpp"

searchable_tree_bag::searchable_tree_bag(void)
{}

searchable_tree_bag::~searchable_tree_bag(void)
{}

searchable_tree_bag::searchable_tree_bag(const searchable_tree_bag & base) : tree_bag(base)
{}

searchable_tree_bag &searchable_tree_bag::operator=(const searchable_tree_bag & base)
{
	if (this != &base)
	{
		tree_bag::operator=(base);
	}
	return (*this);
}

bool searchable_tree_bag::search(node* node, const int value)const
{
	if (!node)
		return (false);
	if (node->value == value)
		return (true);
	if (value < node->value)
		return (search(node->l, value));
	else
		return (search(node->r, value));
}

bool searchable_tree_bag::has(int value)const
{
	return (search(this->tree, value));
}
