#include "metrics.h"

int manhattan(Vec2 p) {
    int ax{p.x < 0 ? -p.x : p.x};
    int ay{p.y < 0 ? -p.y : p.y};
    return ax + ay;
}

int dot_product(Vec2 a, Vec2 b) {
    return a.x * b.x + a.y * b.y;
}
