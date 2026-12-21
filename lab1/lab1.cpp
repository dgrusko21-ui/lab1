#include <cctype>
#include <iostream>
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

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "Введіть значення та дві шкали (C, F, K): ";
    std::string line;
    std::getline(std::cin, line);
    std::cout << "Отримано: " << line << std::endl;
    return 0;
}
