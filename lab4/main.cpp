// lab4 - Установить i-ый бит числа x (0 < x < 10^9) в 0.

#include <iostream>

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
    SetConsoleOutputCP(CP_UTF8);
#endif

    unsigned int x;
    unsigned int i;

    std::cout << "Введите число x (0 < x < 10^9): ";
    std::cin >> x;
    std::cout << "Введите номер бита i, который нужно установить в 0 (счёт с 0 от младшего бита): ";
    std::cin >> i;

    if (x == 0 || x >= 1000000000u) {
        std::cout << "Ошибка: x должен удовлетворять условию 0 < x < 10^9.\n";
        return 1;
    }

    if (i >= 32) {
        std::cout << "Ошибка: номер бита i должен быть в диапазоне 0..31.\n";
        return 1;
    }

    unsigned int mask = ~(1u << i); // маска с нулём в i-ом бите
    unsigned int result = x & mask; // устанавливаем i-ый бит в 0

    std::cout << "Исходное число: " << x << '\n';
    std::cout << "Результат:      " << result << '\n';

    return 0;
}
