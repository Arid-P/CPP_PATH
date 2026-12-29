// main.cpp

#include <iostream>
#include <string>

#include "helper.hpp"
#include "ops.hpp"

int main() {
    int lo{0}, hi{10};

    for (int i = -5; i < 15; i += 2) {
        std::string clamp_message{
                "Clamping " + std::to_string(i) + " between " + std::to_string(lo)
                + " and " + std::to_string(hi) + ": "
        };

        std::cout << clamp_message << clamp_val(i, lo, hi) << '\n';
    }
    std::cout << std::endl; // intention to flush the buffer

    for (int i = 0; i < 10; i += 2) {
        for (int j = 0; j < 15; j += 3) {
            lo = i;
            hi = j;

            if (lo >= hi) {
                continue;
            }

            std::string sum_mesg{
                    "The inclusive sum from " + std::to_string(lo) + " to "
                    + std::to_string(hi) + ": "
            };
            std::cout << sum_mesg << sum_range(lo, hi) << '\n';
        }
    }

    std::cout << "kScale constant: " << kScale << '\n';
    return 0;
}