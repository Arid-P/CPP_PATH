#include <bit>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

void rprint(bool cond, std::string mesg) {
    std::cout << mesg << ": ";
    std::cout << static_cast<int>(cond) << '\n' << '\n';

    return;
}

void bprint(std::uint8_t reg, std::string mesg) {
    std::cout << mesg << ": ";
    std::cout << std::bitset<8>(reg);
    std::cout << '\n' << '\n';

    return;
}

void rbprint(std::int16_t reg, std::string mesg) {
    std::cout << mesg << '\n';

    std::cout << "The decimal: ";
    std::cout << static_cast<int>(reg) << '\n';

    std::cout << "The bitset: ";
    std::cout << std::bitset<12>(reg);

    std::cout << '\n' << '\n';
    return;
}

int main() {
    // first
    {
        std::uint8_t u{0b0000'1010};
        std::int8_t s{-16};
        std::int8_t neg{-5};

        // std::uint8_t u{0b1000'0000}; -> u >> 1
        rbprint(u, "original u");
        u = u >> 1;
        rbprint(u, "shifted right by 1 u");

        // std::int8_t s{-16}; -> s >> 1 and s >> 2
        rbprint(s, "original s");

        s = s >> 1;
        rbprint(s, "shifted by 1 s");

        s = s >> 2;
        rbprint(s, "shifted by 2 s");

        // compare (neg >> 1) vs (neg / 2)
        rbprint(neg, "Originbal, value");
        rbprint(neg >> 1, "neg >> 1");
        rbprint((neg / 2), "neg / 2");
    }

    // second
    {
        // 32 bit promotion
        std::uint8_t a{1};
        rbprint(a, "original a");
        rbprint(a << 8, "32 bit promption a");

        // rotation
        std::uint8_t r{0b1011'0001};
        std::uint8_t mrr{static_cast<std::uint8_t>((r << 2) | (r >> (8 - 2)))};
        std::uint8_t brr{std::rotl(r, 2)};

        rbprint(r, "Original r");
        rbprint(mrr, "manually rotated r");
        rbprint(brr, "bit lib rotated r");
    }

    // third
    {
        // & vs &&
        rbprint((0b0100 & 0b0010), "(0b0100 & 0b0010)");
        rbprint((0b0100 && 0b0010), "(0b0100 && 0b0010)");

        // UBs
        int shift{32};
        rbprint((std::uint32_t{1} << shift),
                ("std::uint32_t{1} << shift " + std::to_string(shift)));

        int neg_lhs{-1};
    
        rbprint((neg_lhs << 1),
                ("neg_lhs << 1 " + std::to_string(neg_lhs)));
    }

    return 0;
}