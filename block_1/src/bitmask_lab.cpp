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

int main() {
    std::uint8_t reg{0b0000'1010};

    // bits 0 4
    reg |= (1u << 0);
    bprint(reg, "bit 0 to 1");

    reg |= (1u << 4);
    bprint(reg, "bit 4 to 1");

    // clear bit 0
    reg &= ~(1u << 0);
    bprint(reg, "bit 0 clear");

    // toggle bit 1 twice
    reg ^= (1u << 1);
    bprint(reg, "First Toogle");

    reg ^= (1u << 1);
    bprint(reg, "Second Toogle");

    // test bit 4 also print raw number
    bprint(reg, "The initial register");
    std::cout << "The initial raw reg number" << ": " << static_cast<int>(reg) << '\n';

    bool test;
    test = (reg & (1u << 4)) != 0;

    rprint((reg & (1u << 4)), "(reg & (1u << 4))");
    rprint(test, "The test ((reg & (1u << 4)) != 0)");
    rprint(((reg & (1u << 4)) == 1), "The (((reg & (1u << 4)) == 1))");

    return 0;
}