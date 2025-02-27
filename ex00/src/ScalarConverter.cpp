#include "../include/ScalarConverter.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

ScalarConverter::ScalarConverter() {}

ScalarConverter::~ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter &src)
{
	*this = src;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &src)
{
	(void)src;
	return *this;
}

void	printDouble(double d)
{
	char c = static_cast<char>(d);
	int i = static_cast<int>(d);
	float f = static_cast<float>(d);

	if (d < 32 || d > 127) {
		std::cout << "Char: Non displayable" << std::endl;
	} else {
		std::cout << "Char: " << "'" << c << "'" << std::endl;
	}
	std::cout << "Int: " << i << std::endl;
	std::cout << "Float: " << std::fixed << std::setprecision(1) << f << "f" << std::endl;
	std::cout << "Double: " << std::fixed << std::setprecision(1) << d << std::endl;
}

void	printFloat(float f)
{
	char c = static_cast<char>(f);
	int	i = static_cast<int>(f);
	double d = static_cast<double>(f);

	if (f < 32 || f > 127) {
		std::cout << "Char: Non displayable" << std::endl;
	} else {
		std::cout << "Char: " << "'" << c << "'" << std::endl;
	}
	std::cout << "Int: " << i << std::endl;
	std::cout << "Float: " << std::fixed << std::setprecision(1) << f << "f" << std::endl;
	std::cout << "Double: " << std::fixed << std::setprecision(1) << d << std::endl;
}

void	printChar(char c)
{
	int	i = static_cast<int>(c);
	float f = static_cast<float>(c);
	double d = static_cast<double>(c);

	std::cout << "Char: " << "'" << c << "'" << std::endl;
	std::cout << "Int: " << i << std::endl;
	std::cout << "Float: " << std::fixed << std::setprecision(1) << f << "f" << std::endl;
	std::cout << "Double: " << std::fixed << std::setprecision(1) << d << std::endl;
}

void	printInt(int num)
{
	char c = static_cast<char>(num);
	float f = static_cast<float>(num);
	double d = static_cast<double>(num);

	if (num < 32 || num > 127) {
		std::cout << "Char: Non displayable" << std::endl;
	} else {
		std::cout << "Char: " << "'" << c << "'" << std::endl;
	}
	std::cout << "Int: " << num << std::endl;
	std::cout << "Float: " << std::fixed << std::setprecision(1) << f << "f" << std::endl;
	std::cout << "Double: " << std::fixed << std::setprecision(1) << d << std::endl;
}

bool	isDisplayable(std::string toConvert)
{
	size_t	toConvertLength = toConvert.length();
	bool	dotPresent = false;

	if (toConvertLength == 0)
		return false;

	for (int i = 0; toConvert[i]; i++)
	{
		char	strPos = toConvert[i];

		if (i == 0 && (strPos == '+' || strPos == '-'))
			continue;

		if (strPos == '.')
		{
			if (!dotPresent && (isdigit(toConvert[i - 1])) && isdigit(toConvert[i + 1]))
			{
				dotPresent = true;
				continue;
			}
			else {
				return false;
			}
		}
		if (strPos == 'f')
		{
			if ((i != (int)toConvertLength && !isdigit(toConvert[i - 1])) || toConvertLength == 1)
				return false;

			continue;
		}
		if (!isdigit(strPos))
		{
			return false;
		}
	}
	return true;
}

void	printResult(std::string toChar, std::string toInt, std::string toFloat, std::string toDouble)
{
	std::cout << "Char: " << toChar << std::endl;
	std::cout << "Int: " << toInt << std::endl;
	std::cout << "Float: " << toFloat << std::endl;
	std::cout << "Double: " << toDouble << std::endl;
}

void	ScalarConverter::convert(std::string toConvert)
{
	int		convertedInt;
	float	convertedFloat;
	double	convertedDouble;

	if (toConvert == "nan" || toConvert == "nanf")
	{
		printResult("impossible", "Impossible", "nanf", "nan");
		return;
	}
	if (toConvert == "-inff" || toConvert == "+inff")
	{
		printResult("impossible", "Impossible", toConvert, toConvert.substr(0, 4));
		return;
	}
	if (toConvert == "-inf" || toConvert == "+inf")
	{
		printResult("impossible", "Impossible", toConvert + "f", toConvert);
		return;
	}

	if (toConvert.length() == 1 && !isdigit(toConvert[0]))
	{
		// CHAR CASE
		unsigned char c = toConvert[0];
		if (c >= 32 && c <= 127) {
			printChar(toConvert[0]);
			return;
		}
	}

	if (!isDisplayable(toConvert)) {
		std::cerr << "Invalid input\n";
		return;
	}

	if (toConvert.length() > 1 && toConvert[toConvert.length()] == 'f') {
		// FLOAT CASE
		std::stringstream toFloat(toConvert);
		if (!(toFloat >> convertedFloat)) {
			std::cerr << "Input [" << toConvert << "] could not be parsed, or there is an overflow\n";
			return;
		}
		printFloat(convertedFloat);
	}
	else if (toConvert.find('.') != std::string::npos) {
		// DOUBLE CASE
		std::stringstream toDouble(toConvert);
		if (!(toDouble >> convertedDouble)) {
			std::cerr << "Input [" << toConvert << "] could not be parsed, or there is an overflow\n";
			return;
		}
		printDouble(convertedDouble);
	}
	else {
		// INTEGER CASE
		std::stringstream toInt(toConvert);
		if (!(toInt >> convertedInt)) {
			std::cerr << "Input [" << toConvert << "] could not be parsed, or there is an overflow\n";
			return;
		}
		printInt(convertedInt);
	}
}
