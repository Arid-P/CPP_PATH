#include "box.h"

int box_area(Box b) {
    return (b.max.x - b.min.x) * (b.max.y - b.min.y);
}

int box_diagonal_manhattan(Box b) {
    Vec2 diag{b.max.x - b.min.x, b.max.y - b.min.y};
    return manhattan(diag);
}
