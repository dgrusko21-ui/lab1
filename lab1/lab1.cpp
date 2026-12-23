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

constexpr double kAbsoluteZeroCelsius = -273.15;
constexpr double kEpsilon = 1e-9;

// Приводить позначення шкали до верхнього регістру.
char normalizeScale(char scale) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(scale)));
}

// Перевіряє, чи підтримується шкала (C, F, K або R).
bool isValidScale(char scale) {
    char s = normalizeScale(scale);
    return s == 'C' || s == 'F' || s == 'K' || s == 'R';
}

// Переводить значення із зазначеної шкали в градуси Цельсія з перевіркою абсолютного нуля.
bool tryToCelsius(double value, char fromScale, double& outCelsius, std::string& errorMessage) {
    double celsius = 0.0;
    switch (normalizeScale(fromScale)) {
    case 'C':
        celsius = value;
        break;
    case 'F':
        celsius = (value - 32.0) * 5.0 / 9.0;
        break;
    case 'K':
        celsius = value - 273.15;
        break;
    case 'R':
        celsius = (value - 491.67) * 5.0 / 9.0;
        break;
    default:
        errorMessage = "Помилка: невідома шкала.";
        return false;

    }


    if (celsius < kAbsoluteZeroCelsius - kEpsilon) {
        errorMessage = "Помилка: температура нижча за абсолютний нуль.";
        return false;
    if (celsius < kAbsoluteZeroCelsius - kEpsilon) {
        errorMessage = "Помилка: температура нижча за абсолютний нуль.";
        return false;
    }

    outCelsius = celsius;
    return true;
}

}

// Переводить значення з градусів Цельсія у цільову шкалу з перевіркою абсолютного нуля.
bool tryFromCelsius(double celsius, char toScale, double& outValue, std::string& errorMessage) {
    if (celsius < kAbsoluteZeroCelsius - kEpsilon) {
        errorMessage = "Помилка: температура нижча за абсолютний нуль.";
        return false;
    }

    switch (normalizeScale(toScale)) {
    case 'C':
        outValue = celsius;
        return true;
    case 'F':
        outValue = celsius * 9.0 / 5.0 + 32.0;
        return true;
    case 'K':
        outValue = celsius + 273.15;
        return true;
    default:
        errorMessage = "Помилка: невідома шкала.";
        return false;
    }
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

    double celsius = 0.0;
    double result = 0.0;
    std::string errorMessage;

    if (!tryToCelsius(input.value, input.fromScale, celsius, errorMessage)) {
        std::cout << errorMessage << std::endl;
        return 1;
    }

    if (!tryFromCelsius(celsius, input.toScale, result, errorMessage)) {
        std::cout << errorMessage << std::endl;
        return 1;
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Результат: " << result << " " << input.toScale << std::endl;
    return 0;
}
