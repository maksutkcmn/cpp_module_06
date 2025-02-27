#pragma once

#include <string>

class	ScalarConverter {
	private:
		ScalarConverter();
	public:
		ScalarConverter(const ScalarConverter &src);
		ScalarConverter &operator=(const ScalarConverter &src);
		~ScalarConverter();

		static void	convert(std::string toConvert);
};
