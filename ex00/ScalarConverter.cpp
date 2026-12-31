#include "ScalarConverter.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

enum Type { CHAR, INT, FLOAT, DOUBLE, INVALID };

static bool isDigit(char c)
{
    return c >= '0' && c <= '9';
}

static Type detectType(const std::string& s)
{
    if (s == "-inff" || s == "+inff" || s == "nanf")
        return FLOAT;
    if (s == "-inf" || s == "+inf" || s == "nan")
        return DOUBLE;
    if (s.length() == 1 && !isDigit(s[0]))
        return CHAR;

    size_t i = 0;
    int digits = 0;
    int dots = 0;

    if (s[0] == '+' || s[0] == '-')
        i++;
    while (isDigit(s[i]) || s[i] == '.')
    {
        if (s[i] == '.')
            dots++;
        else
            digits++;
        i++;
    }
    if (digits == 0 || dots > 1)
        return INVALID;
    if (i == s.length() && dots == 0)
        return INT;
    if (i == s.length())
        return DOUBLE;
    if (dots == 1 && s[i] == 'f' && i + 1 == s.length())
        return FLOAT;
    return INVALID;
}

static void printChar(double d)
{
    std::cout << "char: ";
    if (d != d || d < std::numeric_limits<char>::min() || d > std::numeric_limits<char>::max())
        std::cout << "impossible" << std::endl;
    else if (d < 32 || d >= 127)
        std::cout << "Non displayable" << std::endl;
    else
        std::cout << "'" << static_cast<char>(d) << "'" << std::endl;
}

static void printInt(double d)
{
    std::cout << "int: ";
    if (d != d || d < std::numeric_limits<int>::min() || d > std::numeric_limits<int>::max())
        std::cout << "impossible" << std::endl;
    else
        std::cout << static_cast<int>(d) << std::endl;
}

static bool needsPointZero(double d)
{
    return d == std::floor(d) && std::fabs(d) < 1000000;
}

static bool fitsInFloat(double d)
{
    double max = std::numeric_limits<float>::max();

    return d != d || std::fabs(d) == std::numeric_limits<double>::infinity() || std::fabs(d) <= max;
}

static void printFloat(double d)
{
    std::cout << "float: ";
    if (!fitsInFloat(d))
    {
        std::cout << "impossible" << std::endl;
        return;
    }
    std::cout << static_cast<float>(d);
    if (needsPointZero(d))
        std::cout << ".0";
    std::cout << "f" << std::endl;
}

static void printDouble(double d)
{
    std::cout << "double: " << d;
    if (needsPointZero(d))
        std::cout << ".0";
    std::cout << std::endl;
}

ScalarConverter::ScalarConverter()
{
}

ScalarConverter::ScalarConverter(const ScalarConverter& other)
{
    (void)other;
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter& other)
{
    (void)other;
    return *this;
}

ScalarConverter::~ScalarConverter()
{
}

void ScalarConverter::convert(const std::string& literal)
{
    Type type = detectType(literal);
    double value;

    if (type == INVALID)
    {
        std::cout << "error: not a valid literal" << std::endl;
        return;
    }
    if (type == CHAR)
        value = static_cast<double>(literal[0]);
    else
        value = std::strtod(literal.c_str(), NULL);
    printChar(value);
    printInt(value);
    printFloat(value);
    printDouble(value);
}
