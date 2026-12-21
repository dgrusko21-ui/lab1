#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <windows.h>

char normalizeScale(char scale) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(scale)));
}

bool isValidScale(char scale) {
    char s = normalizeScale(scale);
    return s == 'C' || s == 'F' || s == 'K';
}

double toCelsius(double value, char fromScale) {
    switch (normalizeScale(fromScale)) {
    case 'C': return value;
    case 'F': return (value - 32.0) * 5.0 / 9.0;
    case 'K': return value - 273.15;
    default:  return value;
    }
}

double fromCelsius(double celsius, char toScale) {
    switch (normalizeScale(toScale)) {
    case 'C': return celsius;
    case 'F': return celsius * 9.0 / 5.0 + 32.0;
    case 'K': return celsius + 273.15;
    default:  return celsius;
    }
}

bool isBelowAbsoluteZero(double value, char scale) {
    return toCelsius(value, scale) < -273.15 - 1e-9;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "Введіть значення та дві шкали (C, F, K): ";
    std::string line;
    if (!std::getline(std::cin, line)) {
        return 1;
    }

    std::istringstream iss(line);
    double value = 0.0;
    char fromScale = 0;
    char toScale = 0;
    std::string extra;

    if (!(iss >> value >> fromScale >> toScale) || (iss >> extra)) {
        std::cout << "Помилка: некоректний формат вводу." << std::endl;
        return 1;
    }

    fromScale = normalizeScale(fromScale);
    toScale = normalizeScale(toScale);

    if (!isValidScale(fromScale) || !isValidScale(toScale)) {
        std::cout << "Помилка: невідома шкала (використовуйте C, F або K)." << std::endl;
        return 1;
    }

    if (isBelowAbsoluteZero(value, fromScale)) {
        std::cout << "Помилка: температура нижча за абсолютний нуль." << std::endl;
        return 1;
    }

    double result = fromCelsius(toCelsius(value, fromScale), toScale);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Результат: " << result << " " << toScale << std::endl;
    return 0;
}
