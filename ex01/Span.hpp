#ifndef SPAN_HPP
# define SPAN_HPP

# include <vector>
# include <exception>
# include <algorithm>
# include <iterator>

class Span
{
	private:
		unsigned int		_maxSize;
		std::vector<int>	_numbers;

		Span();

	public:
		Span(unsigned int n);
		Span(const Span &other);
		Span &operator=(const Span &other);
		~Span();

		void			addNumber(int number);
		unsigned int	shortestSpan() const;
		unsigned int	longestSpan() const;

		template <typename InputIt>
		void addRange(InputIt first, InputIt last)
		{
			std::size_t	count = static_cast<std::size_t>(std::distance(first, last));
			std::size_t	free = _maxSize - _numbers.size();

			if (count > free)
				throw FullException();
			_numbers.insert(_numbers.end(), first, last);
		}

		class FullException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};

		class NoSpanException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};
};

#endif