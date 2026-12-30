#include <array>
#include <bitset>
#include <cstdint>
#include <iostream>

bool xor_(std::uint8_t a, std::uint8_t b) {
    return static_cast<bool>(a ^ b);
}

bool and_(std::uint8_t a, std::uint8_t b) {
    return static_cast<bool>(a & b);
}

bool or_(std::uint8_t a, std::uint8_t b) {
    return static_cast<bool>(a | b);
}

std::array<bool, 2> half_adder(bool a, bool b) {
    bool sum{xor_(a, b)}, carry{and_(a, b)};

    return std::array{sum, carry};
}

std::array<bool, 2> full_adder(bool a, bool b, bool carryin) {
    auto [sum1, carry1] = half_adder(a, b);
    auto [sum, carry2] = half_adder(sum1, carryin);

    bool cout{or_(carry1, carry2)};

    return std::array{sum, cout};
}

std::array<std::uint8_t, 3>
ripple_adder(std::uint8_t num1, std::uint8_t num2, bool cin0) {
    bool carryin = cin0;
    std::uint8_t num{0}, sign_overflow{}, unsign_overflow{};

    for (int i = 0; i < 8; i++) {
        std::uint8_t filter{static_cast<std::uint8_t>(1u << i)};
        bool a = and_(num1, filter);
        bool b = and_(num2, filter);

        auto [sum, carry] = full_adder(a, b, carryin);

        if (i == 7 && carry) {
            unsign_overflow = 1;
        }

        if (i == 7 && xor_(carry, carryin)) {
            sign_overflow = 1;
        }

        if (sum) {
            num = num | filter;
        }
        carryin = carry;
    }

    return std::array{num, unsign_overflow, sign_overflow};
}

int main() {
    struct Case {
        std::uint8_t a;
        std::uint8_t b;
        bool cin0;
        const char *label;
    };

    const Case cases[]{
            {5, 3, false, "5 + 3"},
            {100, 50, false, "100 + 50"},
            {255, 1, false, "255 + 1 (-1 + 1)"},
            {0x80, 0x80, false, "128 + 128 (-128 + -128)"},
            {50, static_cast<std::uint8_t>(~20u), true, "50 - 20 (50 + ~20 + 1)"},
    };

    for (const auto &tc : cases) {
        auto [sum, u_ovf, s_ovf] = ripple_adder(tc.a, tc.b, tc.cin0);
        std::cout << tc.label << " => sum=" << static_cast<int>(sum) << " ("
                  << std::bitset<8>(sum) << ")"
                  << " signed=" << static_cast<int>(static_cast<std::int8_t>(sum))
                  << " u_ovf=" << +u_ovf << " s_ovf=" << +s_ovf << '\n';
    }

    return 0;
}

