#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include "Easyfind.hpp"

template <typename T>
static void test(T &c, int value, const char *name)
{
	try
	{
		typename T::iterator it = easyfind(c, value);
		std::cout << name << ": found " << *it << " at index "
				  << std::distance(c.begin(), it) << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << name << ": " << e.what() << std::endl;
	}
}

int main()
{
	std::vector<int> v;
	std::list<int> l;
	std::deque<int> d;

	for (int i = 0; i < 10; i++)
	{
		v.push_back(i * 2);
		l.push_back(i * 2);
		d.push_back(i * 2);
	}
	v.push_back(4);

	test(v, 4, "vector (duplicate)");
	test(l, 10, "list");
	test(d, 18, "deque");
	test(v, 7, "vector (missing)");

	std::vector<int> empty;
	test(empty, 1, "vector (empty)");

	const std::vector<int> cv(v);
	try
	{
		std::vector<int>::const_iterator it = easyfind(cv, 6);
		std::cout << "const vector: found " << *it << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "const vector: " << e.what() << std::endl;
	}
	return 0;
}