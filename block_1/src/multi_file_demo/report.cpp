#include "report.h"
#include <iostream>

void print_summary(Vec2 p, int k, Box b) {
    Vec2 scaled{scale_vec(p, k)};
    std::cout << "scaled: (" << scaled.x << ", " << scaled.y << ")\n";
    std::cout << "manhattan(scaled): " << manhattan(scaled) << '\n';
    std::cout << "box area: " << box_area(b) << '\n';
    std::cout << "box diag manhattan: " << box_diagonal_manhattan(b) << '\n';
}
