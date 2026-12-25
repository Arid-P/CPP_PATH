#include <cstdint>
#include <iostream>

// Two diffeent types bcz if both are same overflow can be a result

// Computing the factoical of a 32 bit integer argument and return ing a 64 bit integer
std::int64_t factorial(std::int32_t);

std::int64_t compute_nCr(std::int32_t n, std::int32_t r) {
    if (n == r) {
        return 1;
    }

    std::int64_t ncr{};
    ncr = (factorial(n) / factorial(n - r)) / factorial(r);

    return ncr;
}

std::int64_t compute_nPr(std::int32_t n, std::int32_t r) {
    if (n == r) {
        return factorial(n);
    }

    std::int64_t ncr{};
    ncr = (factorial(n) / factorial(n - r));

    return ncr;
}

int main() {
    std::cout << "--- Program 13: Factorial, nPr, and nCr ---" << '\n';

    std::int32_t n{}, r{};
    std::cout << "Enter n (total items >= 0): ";
    std::cin >> n;
    std::cout << "Enter r (items chosen, 0 <= r <= n): ";
    std::cin >> r;

    std::int64_t nCr{0}, nPr{0};

    if (n < 0 || r < 0) {
        std::cout << "Invalid inputs! Ensure n >= 0 and 0 <= r <= n." << '\n';
        return 0;
    } else if (n < r) {
        std::cout << "n cannot be less than r." << '\n';
        return 0;
    } else if (n > 20) {
        std::cout << "Cannot compute factorial of variables greater than 20" << '\n';
        return 0;
    } else if (n == 0 || r == 0) {
        nCr = 1;
        nPr = 1;
    }

    std::int64_t fact_n{factorial(n)}, fact_r{factorial(r)};
    if (nCr == 0 || nPr == 0) {
        nCr = compute_nCr(n, r);
        nPr = compute_nPr(n, r);
    }

    std::cout << '\n';
    std::cout << "Factorial (" << n << "!): " << fact_n << '\n';
    std::cout << "Factorial (" << r << "!): " << fact_r << '\n';
    std::cout << "Permutations P(" << n << ", " << r << "): " << nPr << '\n';
    std::cout << "Combinations C(" << n << ", " << r << "): " << nCr << '\n';

    return 0;
}

std::int64_t factorial(std::int32_t x) {
    std::int64_t fact{1};

    while (x > 0) {
        fact *= x;
        x--;
    }

    return fact;
}