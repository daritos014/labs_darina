// lab5 - Пространство имён mathUtils: максимум из трёх целых чисел.

#include <iostream>

#include "functions.hpp"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); // корректная кириллица в консоли Windows
#endif

    int first, second, third;
    std::cout << "Введите три целых числа: ";
    if (!(std::cin >> first >> second >> third)) {
        std::cout << "Ошибка ввода.\n";
        return 1;
    }

    std::cout << "Максимум: " << mathUtils::maxOfThree(first, second, third) << '\n';
    return 0;
}
