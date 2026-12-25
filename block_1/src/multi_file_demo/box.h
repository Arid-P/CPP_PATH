#ifndef BOX_H
#define BOX_H

#include "vec2.h"
#include "metrics.h"

struct Box {
    Vec2 min;
    Vec2 max;
};

int box_area(Box b);
int box_diagonal_manhattan(Box b);

#endif
