#include <cassert>
#include <iostream>

bool nand_g(bool a, bool b) {
    return !(a && b);
}

bool nor_g(bool a, bool b) {
    return !(a || b);
}

// Using nand_g
bool nand_not(bool a) {
    return (nand_g(a, a));
}

bool nand_and(bool a, bool b) {
    return nand_not(nand_g(a, b));
}

bool nand_or(bool a, bool b) {
    return (nand_g(nand_not(a), nand_not(b)));
}

bool nand_xor(bool a, bool b) {
    bool t, u, v;
    t = nand_g(a, b);
    u = nand_g(a, t);
    v = nand_g(b, t);

    return nand_g(u, v);
}

bool nor_not(bool a) {
    return nor_g(a, a);
}

bool nor_and(bool a, bool b) {
    return nor_g(nor_not(a), nor_not(b));
}

bool nor_or(bool a, bool b) {
    return nor_not(nor_g(a, b));
}

bool nor_xor(bool a, bool b) {
    bool t, u, v, w;
    t = nor_g(a, b);
    u = nor_g(a, t);
    v = nor_g(b, t);
    w = nor_g(u, v);

    return nor_not(w);
}

int main() {
    std::cout << "a b | !a  &   |   ^  | nand_ok nor_ok\n";
    for (bool a : {false, true}) {
        for (bool b : {false, true}) {
            bool n_ok = (nand_not(a) == !a) && (nand_and(a, b) == (a && b))
                        && (nand_or(a, b) == (a || b)) && (nand_xor(a, b) == (a != b));

            bool r_ok = (nor_not(a) == !a) && (nor_or(a, b) == (a || b))
                        && (nor_and(a, b) == (a && b)) && (nor_xor(a, b) == (a != b));

            std::cout << a << ' ' << b << " |  " << !a << "  " << (a && b) << "   "
                      << (a || b) << "   " << (a != b) << "  |    " << n_ok << "       "
                      << r_ok << '\n';

            assert(n_ok);
            assert(r_ok);
        }
    }
    return 0;
}
