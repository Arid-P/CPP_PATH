#include "transform.h"

Vec2 scale_vec(Vec2 p, int k) {
    return Vec2{p.x * k, p.y * k};
}
