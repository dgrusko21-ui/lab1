#include <iostream>
#include <string>
#include <windows.h>

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "Введіть значення та дві шкали (C, F, K): ";
    std::string line;
    std::getline(std::cin, line);
    std::cout << "Отримано: " << line << std::endl;
    return 0;
}
