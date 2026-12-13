#include <iostream>
#include <list>
#include <vector>
#include <cstdlib>
#include <climits>
#include <ctime>
#include "Span.hpp"

static void title(const char *s)
{
	std::cout << "\n=== " << s << " ===" << std::endl;
}

int main()
{
	std::srand(std::time(NULL));

	title("Subject example");
	{
		Span sp = Span(5);
		sp.addNumber(6);
		sp.addNumber(3);
		sp.addNumber(17);
		sp.addNumber(9);
		sp.addNumber(11);
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}

	title("Full span");
	try
	{
		Span sp(2);
		sp.addNumber(1);
		sp.addNumber(2);
		sp.addNumber(3);
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	title("Empty and single element");
	try
	{
		Span sp(5);
		sp.shortestSpan();
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
	try
	{
		Span sp(5);
		sp.addNumber(42);
		sp.longestSpan();
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	title("Duplicates (shortest must be 0)");
	{
		Span sp(4);
		sp.addNumber(5);
		sp.addNumber(10);
		sp.addNumber(5);
		sp.addNumber(20);
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}

	title("Extremes (INT_MIN / INT_MAX)");
	{
		Span sp(2);
		sp.addNumber(INT_MIN);
		sp.addNumber(INT_MAX);
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}

	title("Range of iterators (list, 20000 numbers)");
	{
		std::list<int> l;
		for (int i = 0; i < 20000; i++)
			l.push_back(std::rand());
		Span sp(20000);
		sp.addRange(l.begin(), l.end());
		std::cout << "shortest: " << sp.shortestSpan() << std::endl;
		std::cout << "longest:  " << sp.longestSpan() << std::endl;
	}

	title("Range that does not fit");
	try
	{
		std::vector<int> v(10, 1);
		Span sp(5);
		sp.addNumber(1);
		sp.addRange(v.begin(), v.end());
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	title("Copy and assignment");
	{
		Span a(5);
		a.addNumber(1);
		a.addNumber(100);

		Span b(a);
		b.addNumber(50);

		Span c(1);
		c = a;

		std::cout << "a longest: " << a.longestSpan() << std::endl;
		std::cout << "b shortest: " << b.shortestSpan() << std::endl;
		std::cout << "c longest: " << c.longestSpan() << std::endl;
		a.addNumber(7);
		try
		{
			c.addNumber(1);
			c.addNumber(2);
			c.addNumber(3);
			c.addNumber(4);
			c.addNumber(5);
			c.addNumber(6);
		}
		catch (const std::exception &e)
		{
			std::cout << "c: " << e.what() << std::endl;
		}
	}
	return 0;
}