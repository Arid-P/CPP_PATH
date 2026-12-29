# Q&A Solutions — Group `3.1` Verification Gate (`CPP-09 + CPP-10 + CPP-11`)

> **Instructions:** Write `t` or `f` on each `**Answer:**` line (optional 1-line reason next to it). Do not use notes or AI. Reply in chat once filled in.

---

### Question 1

In C++, a variable declared inside an `if` body goes out of scope at that `if` block's closing `}`, unlike Python where `if` variables remain accessible in the enclosing function.

**Answer:** true

---

### Question 2

You run:

```cpp
for (int i{0}; i < 3; ++i) {
    int hits{0};
    ++hits;
}
for (int i{0}; i < 2; ++i) {
    std::cout << i << ' ';
}
```

This fails to compile because `i` is redeclared in the second `for` loop, and `hits` would accumulate to `3` across the first loop.

**Answer:** false

---

### Question 3

You compile a file with `g++ -std=c++20 -Wall -Wextra app.cpp -o app` where an inner `{}` block declares `int total{5};` inside a function that already has `int total{100};`. Neither a compiler warning nor modification of the outer `total` occurs.

**Answer:** false (modification occurs inside the inner {})

---

### Question 4

An uninitialized non-`const` global variable (`int g_runs;`) holds indeterminate garbage until first assigned, just like an uninitialized automatic local variable (`int x;`).

**Answer:** false

---

### Question 5

At global scope, `constexpr int kLimit{10};` and `static int g_secret{0};` both have internal linkage (private to that `.cpp` file), whereas `int g_shared{0};` has external linkage.

**Answer:** true

---

### Question 6

Given:

```cpp
int gen(int seed) {
    static int val{seed};
    return val++;
}
```

Calling `gen(10)` then `gen(50)` returns `10` then `11`, and attempting to read `val` directly inside `main()` causes a compile error.

**Answer:** tue\re

---

### Question 7

An uninitialized `static` local variable (`static int count;`) is automatically zero-initialized once before its first use and retains its value across function calls.

**Answer:** false

---

### Question 8

You write `int a[5]{10, 20};`. Elements `a[2]`, `a[3]`, `a[4]` are `0`, and reading `a[-1]` returns `0` (the last element) in standard C++.

**Answer:** false

---

### Question 9

When you pass a C-style array `int raw[4]{1, 2, 3, 4};` to `void f(int x[])`, executing `x[0] = 99;` inside `f` mutates `raw[0]` in `main()` because the array decays to a pointer.

**Answer:** true

---

### Question 10

You read `int n{}; std::cin >> n;` at runtime and immediately declare `std::array<int, n> buf{};`. This compiles cleanly in standard C++20, and passing `buf` by value to a function preserves `.size()` without mutating the caller's copy.

**Answer:** false

---

### Question 11

Given `std::array<int, 3> a{5, 6, 7};`, executing `a[3]` throws a `std::out_of_range` exception under standard release C++, while `a.at(3)` silently reads out-of-bounds memory.

**Answer:** false

---

### Question 12

Comparing signed `int i` against `v.size()` triggers `-Wsign-compare` under `-Wall -Wextra`, and evaluating `v.size() - 1` when `v` is empty wraps around to a large positive unsigned integer.

**Answer:** true

---

### Question 13

Writing `std::vector<int> a{5};` creates a 1-element vector containing `5`, whereas `std::vector<int> b(5);` creates a 5-element vector of zeros.

**Answer:** true

---

### Question 14

Calling `.pop_back()` on a non-empty `std::vector<int>` returns the removed `int` value, and calling `.pop_back()` on an empty vector safely returns `0`.

**Answer:** falsen

---

### Question 15

Given:

```cpp
void tweak(std::vector<int> v) {
    for (auto x : v) {
        x += 10;
    }
}
```

After calling `tweak(nums)` from `main()`, every element of `nums` has increased by `10`.

**Answer:** false

---

### Question 16

Like Python `str`, `std::string` is immutable (so `s[0] = 'X';` fails to compile), and `.size()` and `.length()` return different values when a string contains spaces.

**Answer:** false

---

### Question 17

Stdin contains `"42\n\nhello\n"`. After `std::cin >> n;`, calling `std::getline(std::cin >> std::ws, s);` sets `s` to `""`, whereas `std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');` followed by `std::getline(std::cin, s);` sets `s` to `"hello"`.

**Answer:** false

---

### Question 18

Passing a `char` from a UTF-8 string directly into `std::isalpha(ch)` without casting to `unsigned char` can be Undefined Behavior if the byte is negative on signed-`char` platforms, even if Linux `glibc` happens not to crash.

**Answer:** true

---

### Question 19

Writing `char s[] = "hi";` creates an array of `sizeof(s) == 2`, and `"hi " + "there"` compiles cleanly to `"hi there"`.

**Answer:** false

---

### Question 20

You build `char tag[3]{'A', 'B', 'C'};` and execute `std::cout << tag;`. Because `tag` has type `char[3]`, `std::cout` stops cleanly after printing `ABC`.

**Answer:** false

---

## Grading & Review (`18 / 20` — `CPP-10 [x]`, `CPP-11 [x]`, `CPP-09 [~]`)

- **Correct (`18`):** Q1, Q2, Q4, Q5, Q6 (`tue\re`), Q8, Q9, Q10, Q11, Q12, Q13, Q14 (`falsen`), Q15, Q16, Q17, Q18, Q19, Q20
- **Incorrect (`2` — `CPP-09`):**
  - **Question 3:** `-Wall -Wextra` does **not** include `-Wshadow` (so no warning fires), and `int total{5};` inside `{}` creates a separate inner variable without touching the outer `total` (`100`).
  - **Question 7:** Unlike automatic stack locals (`int x;`), `static` locals (`static int count;`) live in static storage and **are automatically zero-initialized (`0`) once** before first use.

---

## `CPP-09` Cold Retest (Fill in `**Answer:**` below)

### Retest 1

```cpp
#include <iostream>

int main() {
    int score{50};
    {
        int score{10};
        score += 5;
    }
    std::cout << score << '\n';

    return 0;
}
```

Compiling this with `g++ -std=c++20 -Wall -Wextra` prints a shadowing warning for `score`, and running it prints `15` because `score += 5` updates `score` after resetting it to `10`.

**Answer:** false, false

---

### Retest 2

```cpp
#include <iostream>

int bump() {
    static int hits;
    ++hits;
    return hits;
}

int main() {
    std::cout << bump() << ' ' << bump() << '\n';

    return 0;
}
```

Because `hits` has no `{0}` initializer, calling `bump()` invokes Undefined Behavior by incrementing indeterminate stack garbage on the first call, rather than reliably printing `1 2`.

**Answer:** false


---

## `CPP-09` Retest Grading (`2 / 2` Correct — `CPP-09 [x]` Cleared)

- **Retest 1:** Correct (`false, false` — no warning without `-Wshadow`, and outer `score` prints `50`).
- **Retest 2:** Correct (`false` — `static` locals are automatically zero-initialized once, printing `1 2`).

All Group `3.1` atoms (`CPP-09`, `CPP-10`, `CPP-11`) are now `[x]` cleared.


---

## `CPP-08B` Verification Gate (Multi-File `.h`/`.cpp`, Separate Compilation, ODR & Header Guards)

> **Instructions:** Write `t` or `f` on each `**Answer:**` line (optional 1-line reason next to it). Do not use notes or AI. Reply in chat once filled in.

### Question 1

Writing `#include "ops.hpp"` tells the preprocessor to search only compiler/system include directories (such as `/usr/include`), whereas `#include <ops.hpp>` searches relative to the current `.cpp` file's directory first.

**Answer:** false

---

### Question 2

Header files (`.h` / `.hpp`) normally hold declarations (promising that functions/types exist), whereas `.cpp` files hold the function body definitions so each function is compiled into machine code in only one `.o` file.

**Answer:** true

---

### Question 3

Running `g++ -std=c++20 -Wall -Wextra -Wshadow -c ops.cpp -o /tmp/ops.o` compiles and assembles `ops.cpp` into an object file without invoking the linker, so it succeeds even though `ops.cpp` contains no `main()` function.

**Answer:** true

---

### Question 4

If `ops.o` and `main.o` were compiled with `-fsanitize=undefined`, running `g++ main.o ops.o -o /tmp/app` (without `-fsanitize=undefined` at link time) still succeeds cleanly because UBSan checks are already self-contained inside the `.o` files with no external library symbols needed.

**Answer:** false

---

### Question 5

Suppose `ops.hpp` declares `int clamp_val(int x, int lo, int hi);`, `main.cpp` includes `"ops.hpp"` and calls `clamp_val`, and `ops.cpp` accidentally defines `int clamp_int(int x, int lo, int hi)` instead. Compiling `main.cpp` with `-c` fails immediately at compile time with `undefined reference to 'clamp_val(int, int, int)'`.

**Answer:** false

---

### Question 6

If `ops.hpp` contains a full non-`inline` function body `int dup_fn() { return 1; }` and is `#include`d by both `ops.cpp` and `main.cpp`, both `.cpp` files compile cleanly with `g++ -c`, and linking `ops.o` + `main.o` fails at link time with an ODR `multiple definition` error.

**Answer:** true

---

### Question 7

Wrapping `ops.hpp` in `#pragma once` (or `#ifndef OPS_H` / `#define OPS_H` / `#endif`) prevents `multiple definition` linker errors even if a non-`inline` function body `int dup_fn() { return 1; }` is written inside `ops.hpp` and included in two `.cpp` files.

**Answer:** false

---

### Question 8

Suppose `main.cpp` includes `"helper.hpp"` (which includes `"ops.hpp"`) and then includes `"ops.hpp"` directly, and `ops.hpp` defines `constexpr int kScale{2};`. Without `#ifndef OPS_H` or `#pragma once`, compiling `main.cpp` fails at compile time with a `redefinition` error; adding the guard skips the second inclusion inside `main.cpp`.

**Answer:** true

---

### Question 9

Writing `#ifndef OPS_H` at the top of `ops.hpp`, omitting `#define OPS_H`, and putting `#endif` at the bottom still protects `ops.hpp` against double inclusion, whereas `#pragma once` requires inventing a unique macro name per header.

**Answer:** false


---

## `CPP-08B` Grading (`9 / 9` Correct — `CPP-08B [x]` Cleared)

- **Correct (`9`):** Q1 (`false`), Q2 (`true`), Q3 (`true`), Q4 (`false`), Q5 (`false`), Q6 (`true`), Q7 (`false`), Q8 (`true`), Q9 (`false`).
- `CPP-08B` (`ops_demo` + `9/9` T/F) is `[x]` cleared (`Makefile` deferred to Block 2 `CPP-23`).
