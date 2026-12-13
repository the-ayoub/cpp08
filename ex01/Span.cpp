#include "Span.hpp"

Span::Span() : _maxSize(0)
{
}

Span::Span(unsigned int n) : _maxSize(n)
{
}

Span::Span(const Span &other) : _maxSize(other._maxSize), _numbers(other._numbers)
{
}

Span &Span::operator=(const Span &other)
{
	if (this != &other)
	{
		_maxSize = other._maxSize;
		_numbers = other._numbers;
	}
	return *this;
}

Span::~Span()
{
}

void Span::addNumber(int number)
{
	if (_numbers.size() >= _maxSize)
		throw FullException();
	_numbers.push_back(number);
}

unsigned int Span::longestSpan() const
{
	if (_numbers.size() < 2)
		throw NoSpanException();
	int	min = *std::min_element(_numbers.begin(), _numbers.end());
	int	max = *std::max_element(_numbers.begin(), _numbers.end());
	return static_cast<unsigned int>(max) - static_cast<unsigned int>(min);
}

unsigned int Span::shortestSpan() const
{
	if (_numbers.size() < 2)
		throw NoSpanException();

	std::vector<int> sorted(_numbers);
	std::sort(sorted.begin(), sorted.end());

	unsigned int shortest = static_cast<unsigned int>(sorted[1]) - static_cast<unsigned int>(sorted[0]);
	for (std::size_t i = 2; i < sorted.size(); i++)
	{
		unsigned int diff = static_cast<unsigned int>(sorted[i]) - static_cast<unsigned int>(sorted[i - 1]);
		if (diff < shortest)
			shortest = diff;
	}
	return shortest;
}

const char *Span::FullException::what() const throw()
{
	return "Span: container is full";
}

const char *Span::NoSpanException::what() const throw()
{
	return "Span: not enough numbers to find a span";
}