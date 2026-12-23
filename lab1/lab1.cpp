#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <windows.h>

struct InputData {
    double value = 0.0;
    char fromScale = 0;
    char toScale = 0;
};

// Приводить позначення шкали до верхнього регістру.
char normalizeScale(char scale) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(scale)));
}

// Перевіряє, чи підтримується шкала (C, F, K або R).
bool isValidScale(char scale) {
    char s = normalizeScale(scale);
    return s == 'C' || s == 'F' || s == 'K' || s == 'R';
}

// Переводить значення із зазначеної шкали в градуси Цельсія.
double toCelsius(double value, char fromScale) {
    switch (normalizeScale(fromScale)) {
    case 'C': return value;
    case 'F': return (value - 32.0) * 5.0 / 9.0;
    case 'K': return value - 273.15;
    case 'R': return (value - 491.67) * 5.0 / 9.0;
    default:  return value;
    }
}

// Переводить значення з градусів Цельсія у цільову шкалу.
double fromCelsius(double celsius, char toScale) {
    switch (normalizeScale(toScale)) {
    case 'C': return celsius;
    case 'F': return celsius * 9.0 / 5.0 + 32.0;
    case 'K': return celsius + 273.15;
    case 'R': return (celsius + 273.15) * 9.0 / 5.0;
    default:  return celsius;
    }
}

// Перевіряє, чи температура не нижча за абсолютний нуль (-273.15 °C).
bool isBelowAbsoluteZero(double value, char scale) {
    return toCelsius(value, scale) < -273.15 - 1e-9;
}

// Розбирає рядок виду "<число> <шкала_з> <шкала_в>" без зайвих токенів.
bool parseInput(const std::string& line, InputData& outData) {
    std::istringstream iss(line);
    double value = 0.0;
    char fromScale = 0;
    char toScale = 0;
    std::string extra;

    if (!(iss >> value >> fromScale >> toScale) || (iss >> extra)) {
        return false;
    }

    outData.value = value;
    outData.fromScale = normalizeScale(fromScale);
    outData.toScale = normalizeScale(toScale);
    return true;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "Введіть значення та дві шкали (C, F, K, R): ";
    std::string line;
    if (!std::getline(std::cin, line)) {
        return 1;
    }

    InputData input;
    if (!parseInput(line, input)) {
        std::cout << "Помилка: некоректний формат вводу." << std::endl;
        return 1;
    }

    if (!isValidScale(input.fromScale) || !isValidScale(input.toScale)) {
        std::cout << "Помилка: невідома шкала (використовуйте C, F, K або R)." << std::endl;
        return 1;
    }

    if (isBelowAbsoluteZero(input.value, input.fromScale)) {
        std::cout << "Помилка: температура нижча за абсолютний нуль." << std::endl;
        return 1;
    }

    double result = fromCelsius(toCelsius(input.value, input.fromScale), input.toScale);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Результат: " << result << " " << input.toScale << std::endl;
    return 0;
}
