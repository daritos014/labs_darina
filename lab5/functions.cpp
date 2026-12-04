// lab5 - Определение функции в пространстве имён mathUtils.

#include "functions.hpp"

namespace mathUtils {

// Возвращает наибольшее из трёх целых чисел.
int maxOfThree(int first, int second, int third) {
    int maximum = first;
    if (second > maximum) maximum = second;
    if (third > maximum) maximum = third;
    return maximum;
}

} // namespace mathUtils
