#include "vec2.h"
#include "box.h"
#include "report.h"
#include <iostream>

int main() {
    Vec2 a{2, 3};
    Vec2 b{4, -1};
    Vec2 sum{add_vec(a, b)};
    std::cout << "sum: (" << sum.x << ", " << sum.y << ")\n";

    Box box{Vec2{0, 0}, Vec2{5, 4}};
    print_summary(sum, 2, box);
    return 0;
}
