#include <bitset>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

int main() {
    std::vector<std::int8_t> nums1{5, -5, 23, 127, -128};

    for (auto x : nums1) {
        std::cout << "Original value: " << static_cast<int>(x) << '\n';

        std::cout << "The u8 bit value (x): ";
        std::cout << +static_cast<std::uint8_t>(x) << '\n';
        std::cout << "The u8 bitset of x: ";
        std::cout << std::bitset<8>(static_cast<std::uint8_t>(x)) << '\n';

        std::cout << "\nThe twos complement (~x+1): ";
        std::cout << +static_cast<std::uint8_t>((~static_cast<std::uint8_t>(x)) + 1)
                  << '\n';
        std::cout << "The u8 bitset of twos compliment of x: ";
        std::cout << std::bitset<8>(
                +static_cast<std::uint8_t>((~static_cast<std::uint8_t>(x)) + 1)
        ) << '\n';
        std::cout << "\n\n";
    }

    // part 2
    std::int8_t s{-5};
    std::cout << "The u16 bit value (s): ";
    std::cout << static_cast<std::uint16_t>(s) << '\n';
    std::cout << "The u16 bitset of s: ";
    std::cout << std::bitset<16>(static_cast<std::uint16_t>(s)) << '\n';

    std::cout << "\nThe twos complement (~x+1): ";
    std::cout << static_cast<std::uint16_t>(static_cast<std::uint8_t>(s)) << '\n';
    std::cout << "The u8 bitset of twos compliment of x: ";
    std::cout << std::bitset<16>(
            static_cast<std::uint16_t>(static_cast<std::uint8_t>(s))
    ) << '\n';
    std::cout << "\n\n";

    return 0;
}