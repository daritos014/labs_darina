#include <iostream>

int main() {
    unsigned char data[] = {
        0x79, 0x84, 0x89, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xB4, 0x00, 0x74, 0xFF, 0x00, 0x00, 0xF0, 0x40,
        0x00, 0x00, 0x82, 0xC1,
    };

    // Порядок типов в массиве: long long, short, short, float, float.
    // Младший байт записан первым (little-endian, x86).

    // long long занимает байты 0..7
    const long long value1 = *reinterpret_cast<const long long*>(data + 0);

    // short занимает байты 8..9
    const short value2 = *reinterpret_cast<const short*>(data + 8);

    // short занимает байты 10..11
    const short value3 = *reinterpret_cast<const short*>(data + 10);

    // float занимает байты 12..15
    const float value4 = *reinterpret_cast<const float*>(data + 12);

    // float занимает байты 16..19
    const float value5 = *reinterpret_cast<const float*>(data + 16);

    std::cout << value1 << '\n'
              << value2 << '\n'
              << value3 << '\n'
              << value4 << '\n'
              << value5 << std::endl;

    return 0;
}
