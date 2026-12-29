# C++ Systems Programming Notes (Phase 3: Block 1)

My personal notebook, mental models, and cheat sheets as I transition from Python logic to low-level C++.

---

## 1. Quick Compiler & Tooling Cheat Sheet

- **Standard Build Command:**
  ```bash
  g++ -std=c++20 -Wall -Wextra <file.cpp> -o <binary_name>
  ```
- **Flag Glossary:**
  - `-std=c++20`: Enforces ISO C++20 standard.
  - `-Wall`: Turns on all standard warning diagnostics.
  - `-Wextra`: Turns on extra compiler diagnostics.
  - `-c`: Compiles and assembles to object file (`.o`), stops before linking.
  - `-o <name>`: Names the generated executable.

- **Compilation Pipeline:**
  1. `Preprocessing` (`#include`, text replacement)
  2. `Compilation` (C++ to architecture assembly `.s`)
  3. `Assembly` (Assembly to unlinked machine code `.o`)
  4. `Linking` (Stitches `.o` files with standard runtime/libraries into executable)

- **Debug & Sanitizer Build Flags:**
  - `-g`: Embeds debug symbols (source lines + variable names) for `gdb` and cleaner sanitizer tracebacks.
  - `-fsanitize=undefined`: Enables UBSan runtime checks (signed overflow, out-of-bounds access, etc.).

- **`gdb` Quick Survival Sheet (`CPP-13` preview):** <a id="#gdb_sheet"></a>
  - Launch: `gdb /tmp/<binary>` (or `gdb -tui /tmp/<binary>` for split source view; toggle TUI anytime with `tui enable` or `Ctrl+X` then `A`).
  - **Requires compiling with `-g`.** Like: `g++ -std=c++20 -Wall -Wextra -Wshadow -fsanitize=undefined` **`-g`** `block_1/src/p14_second_largest_in_list.cpp -o /tmp/p14 && /tmp/p14`
  - `b <line>` / `b <func>`: Set breakpoint (`info b` to list, `d <id>` to delete).
  - `r` (`run`): Start program until first breakpoint.
  - `n` (`next`): Step **over** to the next line.
  - `s` (`step`): Step **into** a function call.
  - `c` (`continue`): Resume until next breakpoint or exit.
  - `p <var>` / `info locals`: Inspect one variable / dump all locals in current frame.
  - `bt`: Show call stack (`backtrace`).
  - `q` (`quit`): Exit `gdb`.

---

## 2. What Actually Clicked: Python to C++ Mental Shift

### 2.1 The Core Execution & Machine Model

- **Output:** `<<` pushes data to stream; no auto-newline like in Python.
  - **Python Equivalent `print()`:** `print("Hello")`
  - _Syntax:_
    ```cpp
    std::cout << "Hello\n";
    ```
- **Input:** `>>` extracts and converts directly to variable type because the data type is predefined. NOTE: `cin` automatically skips the leading whitespace so `10 20` is equivalent to `10` enter `20`.
  - **Python Equivalent `input()`:** `x = int(input())`
  - _Syntax:_
    ```cpp
    int x{};
    std::cin >> x;
    ```
- **Blocks:** In cpp whitespace is ignored by the compiler.
  - **Python Equivalent Blocks:** 4-space indentation with `:`
  - _Syntax:_
    ```cpp
    {
        // statements
    }
    ```
- **Statements:** Semicolon `;` terminated. Every expression statement requires `;`.
  - **Python Equivalent Statements:** Newline terminated.
- **Typing:** Static. Type is fixed at compile-time; memory is allocated directly.
  - **Python Equivalent Typing:** Dynamic (`x = 5`).
  - _Syntax:_
    ```cpp
    int x{5};
    ```
- **Quotes:** In cpp `'` and `"` are different data types. `'` are char while `"` are string. In cpp char data type is a single character (1 byte), e.g., `'2'`, `'4'`, `'Z'`, etc. While strings are a sequence/array of multiple characters.
  - **Python Equivalent Quotes:** Both `'` and `"` are same data type, i.e., string (`'hello'` == `"hello"`).

### 2.2 Variables, Immutability, Data Types & Fixed-Width Integers

- **Variable initialization:** Static and several methods to assign. In Modern C++ `{}` brace initialization is prevalent bcz it raises a compile time error if the value inside it doesn't match the data type defined. Like `int x = 4.8;` truncated 4.8 to 4; while `int x{4.9};` raises a compile time error to tell changing the value or data type.
  - **Python Equivalent Initialization:** Dynamic, done through assignment operator (`x = 5`).
  - _Syntax:_
    ```cpp
    int x{5};   // direct brace init
    int y{};    // value init (0)
    ```

- **Constants:** Enforced through two ways:
  - **`const`**: Runtime or compile time constant. Once initialized, it can never change. You can initialize it from inputs like cin.
  - **`constexpr`**: Compile time constant. Must be defined before the compilation occurs.
  - **Python Equivalent Constants:** No run time compulsion, only practice/convention (`PI = 3.14`).
  - _Syntax:_
    ```cpp
    constexpr int gravity{10};
    const int user_choice{input};
    ```

- **Data Types:** Fixed with a wide variety and can be used according to the use.

- **Fixed Width integer:** It provides exact bit (byte) size for different integers, so that least memory is wasted. In windows and Linux the default size for a data type can change (`long` is 32 bits on Windows, 64 on Linux). To prevent this, C++ provides exact-size types via `#include <cstdint>`:
  - `std::int8_t` / `std::uint8_t` (1 byte, 8 bits)
  - `std::int16_t` / `std::uint16_t` (2 bytes, 16 bits)
  - `std::int32_t` / `std::uint32_t` (4 bytes, 32 bits)
  - `std::int64_t` / `std::uint64_t` (8 bytes, 64 bits)  
    _(u means unsigned, positive numbers only)_
  - **Python Equivalent:** No such thing (Python ints have arbitrary precision).

### 2.3 Integer Overflow

- **Overflow:** It is of two types:
  1. **Unsigned Overflow (for unsigned integer) [Well defined]:** cpp just performs modulo $2^N$. For `std::uint8_t` (range $0$ to $255$), $255 + 1$ is guaranteed to wrap around to $0$.
  2. **Signed overflow (for signed integers) [Undefined behavior]:** If a signed overflow occurs then there is no guarantee; the program might crash, produce garbage, or compiler's optimizer might erase your safety checks assuming overflow "is impossible".
  - **Python Equivalent Overflow:** Doesn't happen (Python automatically expands integers).
- **Comparison:** If you compare a signed integer with an unsigned one, then the signed is turned into the unsigned (at same size/byte), then the comparison is performed
  ```cpp
  std::cout << "(-5 < 3u): " << (-5 < 3u);    // (-5 < 3u): 0
  std::cout << "(3u < -5): " << (3u < -5);    // (3u < -5): 1
  std::cout << "(-5 > 3u): " << (-5 > 3u);    // (-5 > 3u): 1
  std::cout << "(3u > -5): " << (3u > -5);    // (3u > -5): 0
  ```

### 2.4 Division, Modulo, Increment Operators

- **Arithmetic Operators:** A slight difference in division (`/`) and modulo (`%`):
  - C++ integer division `/` **truncates toward zero** (discards fractional part). So `-7 / 2` evaluates to `-3` (in Python `int(-7 / 2)`).
  - C++ modulo `%` takes the **sign of the dividend** (the left-hand side / numerator). So `-7 % 3` is `-1`.
  - **Formula Modulo:**  
    $$dividend = \left(\frac{dividend}{divisor}\right) \cdot divisor + (dividend \pmod{divisor})$$
  - **Python Equivalent Division/Modulo:** Python's `//` floors toward negative infinity (`-7 // 2` is `-4`), and Python's `%` takes the sign of the divisor (`-7 % 3` is `2`).

- **Increment Operators:** Two types: pre-increment (`++x`) and post-increment (`x++`). When used as a standalone statement, `++x;` and `x++;` do the same thing: add 1. However, **inside an expression, their return values differ**:
  - `++x` **(Prefix):** Increments first, then returns the new value.
  - `x++` **(Postfix):** Increments, but returns a copy of the old value.
  - **Python Equivalent:** No direct ones available (we use `x += 1`).
  - _Example:_
    ```cpp
    int a{5};
    int b = ++a; // a is 6, b is 6
    int c = a++; // a is 7, c is 6
    ```

### 2.5 Conditionals & Switch Case

- **Conditionals:** In cpp we have `if`, `else if`, and `else`, and the boolean expression must be enclosed in parentheses `(...)`, and in place of `:` & indentation we have curly brackets `{...}` in which the body for each block is present.
  - **Python Equivalent Conditionals:** `if-elif-else`, where the boolean expression is open, and for the body of `if`/`elif`/`else` we use `:` and indentation.
  - _Example:_
    ```cpp
    if (x > 0) {
        std::cout << "Positive\n";
    } else if (x < 0) {
        std::cout << "Negative\n";
    } else {
        std::cout << "Zero\n";
    }
    ```
- **Switch Case:** It can save you time in place of long if-else if-else chains, **but only for integral values (int, long, char, bool, enum)**. The compiler can optimize this using jump tables or branch trees.
  > **_The `break;` line must be present otherwise, the execution will fall in the next case regardless of whether the label matches or not!_**
  - **Python Equivalent Switch:** `match / case` (added in Python 3.10, does not fall through).
  - _Example:_
    ```cpp
    switch (val) {
        case 1:
            std::cout << "One\n";
            break;  // WITHOUT 'break', execution falls right into case 2!
        case 2:
            std::cout << "Two\n";
            break;
        default:
            std::cout << "Other\n";
            break;
    }
    ```

### 2.6 Loops: `for`, `while`, `do-while` & Control

- **Loops:** 3 types in C++:
  1. **`for`**: When range or count is known. Consists of three parts separated by semicolons: `for (initialization; condition; increment)`.
  2. **`while`**: Based on a condition, if false then don't execute.
  3. **`do-while`**: Also based on condition but will execute at least one time. Has a necessary semicolon at the end!
  - **Python Equivalent Loops:** 2 types: `for` and `while`.
  - _Example:_

    ```cpp
    // For Loop
    for (int i{0}; i < 5; ++i) {
        std::cout << i << '\n';
    }

    // While Loop
    int i{0};
    while (i < 5) {
        std::cout << i << '\n';
        ++i;
    }

    // Do-While Loop (runs at least once)
    int choice{0};
    do {
        std::cout << "Enter positive number: ";
        std::cin >> choice;
    } while (choice <= 0); // Semicolon required!
    ```

- **Break & Continue:** Exactly as Python with a slight change in continue:
  - `break;`: Terminates the innermost loop or switch immediately.
  - `continue;`: Moves directly to the end of the loop body. _In a `for` loop, `continue` jumps to the increment statement (`++i`) before re-evaluating the condition._
  - **Python Equivalent:** `break` and `continue`.

### 2.7 Functions

- **Functions:** They have reusable chunk of code. Can be called according to use. (If you don't know function you are doomed).
  - _Syntax_:
    ```
    <data_type> <name_of_function> (<arguments>) {
      <body>
    }
    ```
  - _Example_:

    ```cpp
    #include <cstdint>
    #include <iostream>

    std::int64_t compute_lcm(std::int64_t a, std::int64_t b) {
        std::int64_t gcd{compute_gcd(a, b)};

        if (gcd == 0) {
            std::cout << "The GCD comes to be 0 somehow." << '\n';
            return 0;
        }

        return (a / gcd) * b;
    }
    ```

- **Key Difference & Terms:** Some key terms and how similar key terms differ.
  - **Declaration (prototype) vs. Definition:**  
    `std::int64_t factorial(int n);` tells the compiler the that some function like this exists, like declaring a variable hence declaration. So you can call it before its body appears (before defined).  
    `std::int64_t factorial(int n) { ... }` is the actual implementation or the body of the function. It is like defining the work of a function hence defining.
  - _Parameters_ are the variables in the function header (or in the declaration) (`int n`). _Arguments_ are the values/expressions you pass when called (`factorial(5)`).
  - `void` functions return nothing and can exit early with bare `return;`. Non-void functions **must** return a value on every possible execution path (falling off the end without `return` is Undefined Behavior in C++).
  - Calling `foo(x)` copies `x`'s value into a new parameter variable in foo's stack frame, i.e., in the "function's namespace" (or local scope) a new variable x is created which has the value of `x`. Changing the value of `x` within the function never changes the variable outside.

### 2.8 Modularity, Build Tooling [PARKED / INCOMPLETE — CPP-08B]

- **`.h`, Header Files:** These files have the declaration/signature of the functions/objects that the module provides, no definitions. These act as an interface to `#include` the module, without exposing the whole module.  
  These are imported in `""` like `#include "utilis.h"` to tell that these are developer defined.

- **Why `.h` Files?:** The preprocessor copy and pastes (the linker links their `.o` files) the whole module that is included into the file (`main.cpp`). So if both the module and main files can have 2 copies of the same function, resulting in no compilation as the compiler aborts with `multiple definition of 'square(int)'`.

  > The implementation is defined in `.cpp` file wiht the same primary name, like `mathlib.h`, the interface, and `mathlib.cpp` with the definition.

  ```mermaid
  flowchart TD
      subgraph MOD["math_lib module"]
          H["math_lib.h (Interface / Declarations)"]
          CPP["math_lib.cpp (Implementation / Definitions)"]
          H -->|"#include (contract check)"| CPP
      end

      MAIN["main.cpp (Caller)"]
      H -->|"#include (compile-time declarations)"| MAIN

      CPP -->|"g++ -c"| OBJM["math_lib.o (machine code)"]
      MAIN -->|"g++ -c"| OBJMAIN["main.o (placeholder calls)"]

      OBJM -->|"Linker"| BIN["app (executable)"]
      OBJMAIN -->|"Linker (resolves addresses)"| BIN
  ```

  Example:
  1. Suppose we have `main.cpp`, `helper.cpp` and `mathlib` module (`mathlib.h` and `mathlib.h`). The `mathlib` has one function `int sqauare(int x) { x*x};`. Both `main` and `helper` have to use this module.  
     **_Path 1 (Including `.cpp` file)_**
  2. Both `main.cpp` and `helper.cpp` do `#iclude "mathlib.cpp"`. Now both `main` and `helper` have their own copies of `square_int`. (At the compile time, the preprocessor copy-pastes the `square_int` function into each)
  3. `main` also import `helper`. So now at compile time when the linker try's linking them, it fails as it see 2 copies of the `square_int` function, and aborts compilation with `multiple definition of 'square(int)'`.

  ```mermaid
  flowchart TD
      MLCPP["mathlib.cpp (defines square)"]
      MAIN["main.cpp (#include mathlib.cpp)"]
      HELP["helper.cpp (#include mathlib.cpp)"]

      MLCPP -->|"Preprocessor copy-paste"| MAIN
      MLCPP -->|"Preprocessor copy-paste"| HELP

      MAIN -->|"g++ -c"| MAINO["main.o (HAS square machine code)"]
      HELP -->|"g++ -c"| HELPO["helper.o (HAS square machine code)"]

      MAINO -->|"Linker"| ERR["LINK ERROR: multiple definition of 'square(int)'"]
      HELPO -->|"Linker"| ERR
  ```

  **_Path 2 (Including `.h` file)_** 2. Both `main.cpp` and `helper.cpp` do `#iclude "mathlib.h"` header file and not the `mathlib.cpp` file. Now both `main` and `helper` have the declaration of `square_int` from the `.h` file. 3. Since the definition is in `mathlib.cpp`, so when the linker tries to link them it only sees the declaration, and not the definition, hence it can link the files successfully.

  ```mermaid
  flowchart TD
      H["mathlib.h (declares square only)"]
      MLCPP["mathlib.cpp (defines square once)"]
      MAIN["main.cpp (#include mathlib.h)"]
      HELP["helper.cpp (#include mathlib.h)"]

      H -->|"Preprocessor (contract)"| MLCPP
      H -->|"Preprocessor (declaration)"| MAIN
      H -->|"Preprocessor (declaration)"| HELP

      MLCPP -->|"g++ -c"| MLO["mathlib.o (SINGLE square definition)"]
      MAIN -->|"g++ -c"| MAINO["main.o (placeholder call)"]
      HELP -->|"g++ -c"| HELPO["helper.o (placeholder call)"]

      MLO -->|"Linker"| BIN["app (executable)"]
      MAINO -->|"Linker (resolves address)"| BIN
      HELPO -->|"Linker (resolves address)"| BIN
  ```

  - Another advantage of this is that the `mathlib.cpp` needs to be compiled only once to `mathlib.o` file and the linker can link it from `mathlib.h` automatically, saving us time.

- **Include Guards & Directives:** `.h` files were to protect from importing the `.cpp` file so that only one definition of every object remain. But let's say we have a diamond import, or we have separate imports, but each of them share a file, and then all of them are again imported into a file. (E.g., you can imagine three levels. The first level has a single file, a shared one. The second level are the various modules, and the third one is the main file. Then here the shared file will be repeated during linking, so we need to protect against it) Hence we have guards or directives.
  - Directives start with `#` and end at the newline — never put `;` at the end, and never wrap macro names in quotes.
  - `#define FOO` simply tells the preprocessor: "Add `FOO` to the list of defined names."
  - `#ifndef FOO` literally means `if not defined FOO`.
  - `#endif` closes that `#ifndef` block (the preprocessor equivalent of `}`).
  1. **`#ifndef / #define / #endif`:** We wrap the entire file with this to protect it. E.g:

  ```cpp
  // ops.h
  #ifndef OPS_H
  #define OPS_H // Convention: FILENAME_H or PROJECT_FILENAME_H in ALL_CAPS.

  constexpr int kScale{2};
  int clamp_val(int x, int lo, int hi);

  #endif
  ```

  Standard C++ preprocessor guard. First include defines `OPS_H`; any second include in the same `.cpp` sees `OPS_H` already defined and skips the body. Risk: two headers accidentally choosing the same macro name silently skip the second header. 2. **`#pragma once`:** Non-standard (yet supported by GCC, Clang, and MSVC) single-line directive telling the compiler to include that file at most once per translation unit — shorter, zero macro-name collisions, slightly faster.

  ```cpp
  // ops.h
  #pragma once

  constexpr int kScale{2};
  int clamp_val(int x, int lo, int hi);
  ```

  Rare edge case: hardlinked/duplicated copies of the same file at different paths can bypass it.

> **Critical limit of BOTH:** Guards only protect within one `.cpp` translation unit. Each `.cpp` starts with a clean preprocessor state, so putting a normal function definition (`int add(int a, int b) { ... }`) in `ops.h` still fails at link time with multiple definition (ODR violation) even with `#pragma` once.

### 2.9 Scope (Block, Global, `static`), Duration & Shadowing

- **Variable's Properties:** Every variable in C++ has two separate properties enforced by the compiler:
  1. Scope (visibility): Where in the source code a name can be referenced.
  2. Storage duration (lifetime): When the variable's memory is allocated and destroyed at runtime.

- **Scope Creation & Auto Storage Duration:** In `C++` every `{ ... }` block creates it own block scope. SO `if`, `for`, etc have their own scopes unlike Python's `if`, `for`, `while`. . A variable defined inside `{ ... } `is visible only from its definition down to that block's closing `}` (compile-time rule), and has automatic storage duration by default. It is created when control reaches its definition and destroyed when control exits the closing `}`. E.g.

  ```cpp
  #include <iostream>

  int main() {
  	int n{7};
  	if (int rem{n % 2}; rem == 0) {
  		std::cout << n << " even (rem=" << rem << ")\n";
  	} else {
  		std::cout << n << " odd (rem=" << rem << ")\n"; // rem still in scope in else
  	}
  	// rem is destroyed here

      for (int i{0}; i < 2; ++i) {
          int count{0};      // created fresh on each iteration
          ++count;
          std::cout << i << ':' << count << '\n'; // prints 0:1 then 1:1
      }
      // std::cout << count; // COMPILE ERROR: 'count' was not declared in this scope
      // std::cout << i;     // COMPILE ERROR: 'i' was not declared in this scope
  }
  ```

- **Variable shadowing:** If an inner `{ ... }` **declares** a new variable with the same name as an outer variable, then the inner one **hides** (shadows) **the outer one's value** temporarily inside the `{ .. }` (the inner name hides (shadows) the outer one inside the inner block without touching the outer variable's value). E.g.

  ```cpp
  #include <iostream>

    int main() {
  	int x{0};

  	if (0 == 0) {
  		int x{5}; // re declares x inside {} so it shadows the outer x
  		std::cout << x << '\n'; // displays 5
  	}
  	std::cout << x << '\n'; // displays 0 as the inner x's duration was finished
  }
  ```

- **`-Wshadow`:** Since shadowing is legal in C++ so even `-Wall -Wextra` stays silent. Hence, we use `-Wshadow` to catch it. E.g. if we run the above program with this flag we get:

  ```txt
  CPP_PATH/block_1/src on  main [!]
  ❯ g++ -std=c++20 -Wall -Wextra -Wshadow r.cpp -o r && ./r
  r.cpp: In function ‘int main()’:
  r.cpp:7:21: warning: declaration of ‘x’ shadows a previous local [-Wshadow]
  	7 |                 int x{5}; // re declares x inside {} so it shadows the outer x
  	|                     ^
  r.cpp:4:13: note: shadowed declaration is here
  	4 |         int x{0};
  	|             ^
  5
  0
  ```

- **Global Variable:** A variable declared outside all functions (`int g_calls;` or `constexpr int kMax{100};`) has file scope and static storage duration (allocated before `main()` starts and destroyed after `main()` ends). Uninitialized `non-const` `globals` are zero-initialized automatically. Any function can silently read or overwrite a mutable global, creating hidden coupling and making functions unpredictable/hard to test. Use `constexpr` / `const` `globals` for read-only constants. E.g.:

  ```cpp
  #include <iostream>

  constexpr int kStep{2}; // safe read-only global (internal linkage)
  int g_total;            // mutable global: zero-initialized to 0 (avoid!)

  void bump() { g_total += kStep; } // silent side effect

  int main() {
  	bump();
  	std::cout << g_total << '\n'; // 2
  }
  ```

- **`static` Keyword:** It simply splits the scope and duration of a variable. The scope of the variable remains same but the duration changes to until `main()` ends (static storage duration). Created and **initialized only once—the first time execution** reaches its definition (default-initialized to 0 if omitted). Survives across function calls until program exit (never reset on subsequent entries). Because the initializer runs only on the first call, passing a new argument on a later call will not re-initialize it. Also, mutable `static` locals make a function stateful/non-reentrant (same call, different output)
  Examples:

  ```cpp
  #include <iostream>

  void tick() {
  	int auto_c{0};        // recreated & reset to 0 every call
  	static int stat_c{0}; // created & initialized to 0 ONCE
  	std::cout << ++auto_c << ' ' << ++stat_c << '\n';
  }

  int main() {
  	tick(); // 1 1
  	tick(); // 1 2
  	tick(); // 1 3
  	// auto_c resets to 0 every time while static persists
  }
  ```

  ```cpp
  #include <iostream>

  int next_from(int start) {
  	static int val{start}; // runs ONLY on the first call!
  	return val++;
  }

  int main() {
  	std::cout << next_from(10) << '\n'; // 10 (val becomes 11)
  	std::cout << next_from(99) << '\n'; // 11 (99 is ignored; val becomes 12)
  }
  ```

  | Declaration                       | Scope (who can see it)    | Storage Duration (lifetime) | Linkage                   |
  | --------------------------------- | ------------------------- | --------------------------- | ------------------------- |
  | `int x{};` (inside `{}`)          | Block `{}` only           | Automatic (dies at `}`)     | None                      |
  | `static int s{};` (inside `{}`)   | Block `{}` only           | Static (lives across calls) | None                      |
  | `static int g{};` (outside funcs) | This `.cpp` file          | Static (entire program)     | Internal (file-private)   |
  | `int g{};` (outside funcs)        | This `.cpp` file + others | Static (entire program)     | External (program-public) |

- **`Linakge`:** Like scope is the answer to "Which lines in THIS `.cpp` file can see the name?", linkage is answer to **"Which lines in THIS `.cpp` file can see the name?"**. In C++, `const/constexpr` `globals` and `static` `globals` also have _internal linkage_ — private to that `.cpp` file, whereas `non-const` `non-static` `globals` have _external linkage_

> C++ quirk: the keyword static means two different things depending on where you write it: on a global, it restricts linkage to this file; on a local, it extends lifetime to the whole program.

### 2.10 Arrays (C-Style, `std::array<T, N>`, `std::vector<T>`)

- **Array:** An array stores `N` values of one single type `T` back-to-back in contiguous memory (`0` to `N - 1`), so element `i` sits at `base_address + i * sizeof(T)` with zero extra pointer hops. Here negative indices are undefined behavior as they access the memory before the start of the array in RAM. In C++ several methods exist to define an array, but we prefer only 2 type mostly.

- **C-Style Array & Cons:** These are defined like how arrays are defined in C as suggested by the name.
  - Syntax: `<T> name[<N>]{default_value_if_any};`
  - Here `N` must be a compile-time constant (`constexpr`), runtime is not allowed.
  - E.g.:
    - `int a[5];` → uninitialized garbage (never do this).
    - `int a[5]{};` → `{0, 0, 0, 0, 0}` (all zeroed).
    - `int a[5]{10, 20};` → {`10, 20, 0, 0, 0}` (unlisted tail zeroed).
    - `int a[]{1, 2, 3};` → compiler deduces length `3`.
  - Disadvanatges:
    1. No `.size()` member: It is a raw memory block, not an object.
    2. Zero bounds checking: `a[5]` or `a[-1]` compiles silently and reads/corrupts adjacent memory (UB).
    3. Pointer decay: Passing `a` into a function silently strips its length and turns it into a pointer. (NIGHTMARE!!!!!!)

- **`std::array<T, N>` (`#include <array>`):** It wraps a fixed compile-time size `N` in a proper C++ object with **zero heap allocation / zero extra overhead**, does not decay when passed by value, and provides `.size()` and `.at()`.
  - Syntax: `std::array<T, N> name{default_value_if_any}`
  - E.g:

    ```cpp
    #include <array>
    #include <iostream>

    int main() {
    	std::array<int, 3> a{1, 2, 3};
    	std::cout << a[1] << '\n';
    	std::cout << a[2] << '\n';
    	std::cout << a.size();
    }
    ```

- **`[]` vs `.at()` & `.size()`:** `arr[i]`is unchecked (fastest, silent UB if `i >= arr.size()`). `arr.at(i)` → bounds-checked at runtime (throws `std::out_of_range` if out of bounds). `.size()` returns unsigned `std::size_t`. `arr.size() - 1` when `size() == 0` wraps around to a huge unsigned number (`18446744073709551615`). `std::size_t `is the standard library's unsigned integer type for sizes, byte counts, and container indices (defined in `<cstddef>`, and automatically available when you include `<array>`, `<vector>`, `<string>`, or `<iostream>`). E.g.:

  ```cpp
  #include <array>
  #include <iostream>

  int main() {
  	std::array<int, 3> a{1, 2, 3};
  	// std::cout << a[3] << '\n';    // UB (caught by -fsanitize=undefined)
  	std::cout << a.at(3) << '\n';    // throws std::out_of_range cleanly
  }
  ```

  ```cpp
  #include <array>
  #include <iostream>

  int main() {
  	std::array<int, 3> nums{4, 8, 12};

  	for (int i{0}; i < nums.size(); ++i) { // no -Wsign-compare
  		std::cout << nums[i] << ' ';
  	}
  	std::cout << '\n';

  	for (std::size_t i{0}; i < nums.size(); ++i) { // no -Wsign-compare
  		std::cout << nums[i] << ' ';
  	}
  	std::cout << '\n';
  }
  ```

- **`std::vector<T>` (`#include <vector>`):** For a dynamic array (not fixed length). A **dynamic-size contiguous array**. Under the hood, a `std::vector` keeps a small 3-field header on the stack (pointer to heap storage, current `size`, allocated `capacity`) and stores elements contiguously on the heap so it can grow and shrink at runtime.
  - Syntax:
    1. `std::vector<T> name{default_values_if_any};` (curly braces `{}` favor the element-list constructor),
    2. `std::vector<T> name(count_of_default_value, default_value);` (parentheses () call the count constructor).
  - E.g.:
    - `std::vector<int> a{};` empty vector (size() == 0).
    - `std::vector<int> b{10, 20, 30};` → 3 elements [10, 20, 30].
    - `std::vector<int> c{5};` → 1 element [5]
    - `std::vector<int> d(5);` → 5 zero-initialized elements [0, 0, 0, 0, 0]
    - `std::vector<int> e(5, 9);` → 5 elements [9, 9, 9, 9, 9].

- **Core Operations & Traps on `vector`:**
  - `.size()` → returns `std::size_t` (unsigned count).
  - `.empty()` → returns `bool` (`true` when `size() == 0;`).
  - `.push_back(val)` → appends `val` to the end (size increases by 1; C++ equivalent of Python `.append()`).
  - `.pop_back()` → removes the last element and returns `void` (unlike Python .`pop()`, it does not return the popped value).
  - _Trap: calling .pop_back() on an empty vector is Undefined Behavior—always guard with if (!v.empty())._
  - `.at(i)` vs `[i]` → same rule as `std::array`.

- **Value Range - `for`:** Use this we can visit every element cleanly with zero index math and zero `-Wsign-compare`. **Syntax:** `for (auto x : v)` (or `for (int x : v)`). This is strictly for reading (can you for others but don't). E.g.:

  ```cpp
  #include <iostream>
  #include <vector>

  int main() {
  	std::vector<int> a{5, 6, 7, 8};

  	a.push_back(99);          // [5, 6, 7, 8, 99]
  	a.pop_back();             // [5, 6, 7, 8] (returns void)
  	std::cout << a.size() << '\n'; // 4

  	for (auto x : a) { x *= 10; }                // modifies local copy only
  	for (std::size_t i{0}; i < a.size(); ++i) { a[i] += 1; } // modifies v
  	for (auto x : a) { std::cout << x << ' '; }      // prints: 2 3 4
  }
  ```

- **Pass-by-value**: Passing `std::vector<int> v` to a function copies the entire vector into the function's parameter. Mutating `v` inside that function leaves the caller's vector untouched — return a value or new vector instead. E.g.:

  ```cpp
  #include <iostream>
  #include <vector>

  int main() {
  	std::vector<int> v{1, 2, 3};
  	for (auto x : v) { x *= 10; }                    // modifies local copy only
  	for (std::size_t i{0}; i < v.size(); ++i) { v[i] += 1; } // modifies v
  	for (auto x : v) { std::cout << x << ' '; }      // prints: 2 3 4
  }
  ```

### 2.11 Strings, String Inputs (`cin`, `getline`)

- **`std::string` (`#include <string>`) :** It is a **dynamic, mutable** sequence of `char` bytes (conceptually like a `std::vector<char>` specialized for text). They, too, don't support negative indices. They have `.length()` & `.size()` (same, and return `std::size_t`), `[i]`, `.at(i)`, `.empty()` like `vector` and can iterate using indices or `for (char ch: str) {...}`. E.g.:

  ````cpp
  #include <iostream>
  #include <string>

  	int main() {
  	std::string s{"hi"};
  	s += " cpp";           // "hi cpp"
  	s[0] = 'H';            // mutable: "Hi cpp"
  	std::cout << s << " (" << s.length() << ")\n"; // Hi cpp (6)
  	}
  	```

  ````

- **`std::cin >> s` & `std::getline(std::cin, s)`:** The former skips leading whitespace and stops at the first space, tab, or newline (reads one token/word). The latter reads an entire line including spaces up to `'\n'`, consumes `'\n'`, and discards it (not stored in `s`). E.g.:

  ```cpp
  std::string s{};
  std::cin >> s; // stdin: "  hello world\n"
  // s == "hello"  |  " world\n" remains in stdin buffer
  ```

  ```cpp
  std::string s{};
  std::getline(std::cin, s); // stdin: "  hello world\nnext\n"
  // s == "  hello world"  |  '\n' discarded  |  "next\n" remains in buffer
  ```

- **The problem with `getline`, `cin`:** `std::cin >> x;` reads x and leaves the user's trailing `'\n'` sitting in the stream buffer. Calling `std::getline(std::cin, s)` immediately afterward sees that leftover `'\n'` first and reads "" **(empty string)!**. There are 2 fixes for this, two of them are:
  1.  Use `std::getline(std::cin >> std::ws, s);` Here the `std::ws` is an input manipulator (`std::cin >> std::ws`) that keeps eating every whitespace character (`' ', '\t', '\n'`) at the front of the buffer until it hits a non-whitespace character. Great before a single non-empty text prompt; bad if an intentional blank line means "stop" because `std::ws` eats the blank line.
  2.  `std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); `(`#include <limits>`) — discards only up through the one leftover `'\n'` from the previous line, preserving any intentional blank line after it. `std::cin.ignore(count, delim):` Reads and discards characters from the buffer until either count characters have been discarded or the character `delim ('\n')` has been found and discarded. `std::streamsize:` The signed integer type `iostreams` use for character counts (from `<iostream>/<ios>`). [`std::numeric_limits<T>`](#limits). Plain English: "Flush everything left on the current input line, up through its `'\n'`."
  - **E.g. (buffer trace comparisons):**
    1. **Trailing spaces after a number (`stdin: "42   \nAri Verma\n"`):**
       - `std::cin >> n;` leaves buffer: `"   \nAri Verma\n"`
       - `std::cin.ignore();` _(no args)_ → eats only 1 `' '`, leaves `"  \nAri Verma\n"` → `getline` reads `"  "` (**broken**).
       - `std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');` → eats `"   \n"` → `getline` reads `"Ari Verma"` (**clean**).
       - `std::getline(std::cin >> std::ws, s);` → eats `"   \n"` → `s == "Ari Verma"` (**clean**).
    2. **Intentional leading spaces (`stdin: "42\n   indented\n"`):**
       - `std::cin >> n;` leaves buffer: `"\n   indented\n"`
       - `std::getline(std::cin >> std::ws, s);` → `std::ws` eats `'\n'` **and** `"   "` → `s == "indented"` (indentation stripped).
       - `.ignore(max, '\n')` + `std::getline(std::cin, s);` → eats **only** the first `'\n'` and stops → `s == "   indented"` (indentation preserved).
    3. **Intentional blank line as stop signal (`stdin: "42\n\n"`):**
       - `std::cin >> n;` leaves buffer: `"\n\n"`
       - `std::getline(std::cin >> std::ws, s);` → `std::ws` eats **both** `'\n'`s and **hangs waiting** for non-whitespace input.
       - `.ignore(max, '\n')` + `std::getline(std::cin, s);` → eats **only** `42`'s `'\n'`; `getline` hits the second `'\n'` and returns `s == ""` (**clean stop**).
    4. **Code Examples:**
       ```cpp
       int n{};
       std::string s{};
       std::cin >> n;                        // stdin: "42\n\nhello world\n"
       std::getline(std::cin >> std::ws, s); // std::ws eats BOTH '\n's!
       // n == 42, s == "hello world" (cannot detect intentional blank line)
       ```
       ```cpp
       int n{};
       std::string s{};
       std::cin >> n; // stdin: "42\n\nhello world\n"
       std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // eats ONLY 42's trailing '\n'
       std::getline(std::cin, s);
       // n == 42, s == "" (preserves the intentional blank line!)
       ```

- **C-Style Strings:** Before `std::string` existed, C stored text as raw char arrays terminated by a zero byte `'\0'` (ASCII `0`, the null terminator). That layout is still baked into every double-quoted literal in C++: "abc" is not a `std::string`—it is an array of type `const char[4]` containing {`'a', 'b', 'c', '\0'}`.

> **Concatenation trap**: `"hi " + "there"` fails to compile. Both operands are `const char[N]` arrays that decay to `const char*` pointers, and C++ cannot add two memory addresses. At least one operand must be a `std::string` (`std::string{"hi "} + "there"`).

- **Null-Terminated C-Strings:**
  - `char s[] = "hi";` creates a 3-byte array `{'h', 'i', '\0'}`.
  - Functions expecting a C-string (including `std::cout << s`) read byte-by-byte until they hit `'\0'`. If `'\0'` is missing (`char bad[2]{'x', 'y'};` `std::cout << bad;`), `std::cout` reads past the array into random stack memory (Undefined Behavior). Fixed-size char buffers also risk overflow (`char buf[2] = "hi"`; fails because 3 bytes don't fit).

- **Parse Space separated integers from a String:** To parse space-separated numbers out of a `std::string` line (from `std::getline`), wrap the string in `std::istringstream`. It accepts the string even if it has character, it parses till it sees a non digit or non whitespace character.
  - E.g.:

    ```cpp
    #include <iostream>
    #include <sstream>
    #include <string>
    #include <vector>

    std::vector<double> parse_line(std::string line) {
    	std::istringstream iss{line};
    	std::vector<double> nums{};
    	double val{};

    	while (iss >> val) {
    		nums.push_back(val);
    	}

    	return nums;
    }

    int main() {
    	auto res = parse_line("10 20 -1 -3 -5 -6 30 49 AINHDOEB");

    	for (auto x : res) {
    		std::cout << x << '\n';
    	}

    	return 0;
    }
    ```

  ```
  - **Working model:**
    - Constructing `std::istringstream iss{line};` does **not** pre-extract numbers—it copies `line`'s raw text into an in-memory input stream buffer so `iss` behaves just like `std::cin` (reading from `line` instead of the keyboard).
    - On each iteration of `while (iss >> val)`, `iss >> val` skips whitespace, tries to parse the next number into `val`, and **returns `iss` itself**.
    - `while (...)` converts `iss` to `bool`: **`true`** if extraction succeeded, **`false`** when `iss` runs out of text (`eofbit`) or hits non-numeric characters like `"AINHDOEB"` (`failbit`), cleanly ending the loop.
    - *(Same mechanism across all C++ streams: `std::cout << x` also returns `std::cout` itself and converts to `bool`—which is why `<<` chaining works and why `std::cout` turns `false` if a write fails, such as a full disk or broken pipe.)*
  ```

> All stream (`std::cout`, `std:cin`, `std::istringstream`, etc) objects return themselves.

- **Converting Numbers to `std::string` (`std::to_string` vs. `std::ostringstream`):**
  - `static_cast<std::string>(x)` fails because `std::string` has no constructor accepting numeric types (`int`, `double`).
  - **`std::to_string(val)` (`#include <string>`):** Good for integers (`std::to_string(42)` → `"42"`), **but** for `double`/`float` it always pads to 6 decimal places (`std::to_string(45.2)` → `"45.200000"`).
  - **`std::ostringstream` (`#include <sstream>`):** The output twin of `std::istringstream`. Anything inserted with `<<` formats identically to `std::cout` (`45.2` → `"45.2"`, `10.0` → `"10"`), and `.str()` extracts the resulting `std::string`.
    - E.g.:

      ```cpp
      #include <sstream>
      #include <string>
      std::ostringstream oss{};
      oss << 45.2;
      std::string s{oss.str()}; // "45.2"
      ```

### 2.12 File I/O (`<fstream>`)

- **`<fstream>`:** `std::cin` and `std::cout` (from `<iostream>`) read from and write to the terminal, so data disappears when the process exits. `<fstream>` provides file streams built on the exact same stream interface (`>>`, `<<`, `std::getline`):
  - `std::ifstream` (input file stream): reads bytes/text from an existing file on disk.
  - `std::ofstream` (output file stream): writes bytes/text to a file on disk (creating the file if needed, assuming the parent directory exists).
- **Opening a File:** There are 2 types based upon whether file path is known at declaration or not:
  1.  **If known** we can use the \*_constructor_, it constructs the object and opens the file immediately. E.g. `std::ofstream fout{"/tmp/out.txt"}`.
  1.  **If Unknown** we can use the \*_constructor along with `.open()`_, in it, we first construct/declare the object and then open the file later. E.g. `std::ifstream fin; fin.open("/tmp/in.txt");`. We can use this when taking in the file path.

- **Relative paths & `cwd`:** A relative path like `"data.txt"` is not resolved relative to your `.cpp` file or the compiled binary's location; the OS resolves it relative to the current working directory (`cwd`) of the shell that launched the process.

- **Example for the above three points**:
  1.  ```cpp
      std::ofstream fout{"/tmp/scores.txt"};
      fout << 42 << '\n';
      ```
  2.  ```cpp
      std::ifstream fin;
      fin.open("/tmp/scores.txt");
      ```
  3.  _Relative path resolution:_ If your shell `cwd` is `~/Programing-Workspace/CPP_PATH` and you run `/tmp/app.out` (app.out is the compiled machine code of `app.cpp`) which opens `"notes.txt"`, the OS looks for `~/Programing-Workspace/CPP_PATH/notes.txt` — **not** `/tmp/notes.txt.`

- **Output Open Modes (`std::ios::trunc` vs `std::ios::app`):** `<fstream>` lets you pass an optional `openmode` flag (from `std::ios`, included via `<fstream>`) as the second argument to `std::ofstream` or `.open(...)` to control what happens if the target file already exists. Here the `ios` stands for input output stream.
  1.  **Default (`std::ios::trunc` — truncate):** If `/tmp/a.txt` already exists, its previous contents are erased immediately when the stream opens (shrunk to 0 bytes), before you write anything. If it doesn't exist, it is created. (Equivalent to Python's `"w"` mode.) `std::ofstream fout{"/tmp/a.txt"};` implicitly uses `std::ios::out | std::ios::trunc`.
  2.  **Append (`std::ios::app`):** s`td::ofstream fout{"/tmp/a.txt", std::ios::app};` preserves existing contents and writes all new output at the end of the file. If the file doesn't exist, it is still created. (Equivalent to Python's `"a"` mode.)

- **Stream Failure Check:** In C++, `<fstream>` does not throw exceptions or crash by default when an open fails. Instead, it silently sets an internal error state (`failbit`) on the stream object. To protect from this we can either directly do `!fin` and `!fout` (`static_cast<bool>(fin)`) checks whether the stream has any error flag set (catching both failed opens and subsequent read/write/parse errors); or `fin.is_open()` checks strictly whether the OS file handler opened or not. E.g.:

  ```cpp
  #include <fstream>
  #include <iostream>

  int main () {
  std::ifstream fin{"/tmp/missing.txt"};
  	if (!fin) {
  		std::cerr << "Error: could not open input file\n";
  		return 1;
  	}

  	std::ofstream fout{"/tmp/no_such_dir/out.txt"};
  	if (!fout) {
  		std::cerr << "Error: could not open output file\n";
  		return 1;
  	}

  	return 0;
  }
  ```

- **RAII Close:** In C++, `fstream`s follow RAII (Resource Acquisition Is Initialization), the stream object owns the OS file handle, and the moment the variable leaves its `{ ... }` scope (or `return` runs), its destructor automatically flushes buffered bytes to disk and closes the file. You do not need `.close()` at the end of a function or block.

- **Why still Explicit `.close()`:** It matters 2 simple cases, when 1 variable use 2 files, or when write then read.
  1.  Calling fout.open(`"b.txt"`) while `fout` is still attached to `"a.txt"` fails (`failbit` gets set) unless you call `fout.close()` first.
  2.  `std::ofstream` buffers writes in memory instead of straight to the OS file. If you write via `fout` and open a `std::ifstream` on that same file before `fout` has closed or flushed, the reader can see an empty or incomplete file.

- **Read Loops:**When reading a file of unknown length, you want the loop to stop the moment no more valid items/lines remain. For this we have 3 methods but only 2 are good.
  1.  **`while (!fin.eof())`**. It is more of a bug. `eofbit` does not peek ahead at the next unread byte. It only flips to true after a read operation tries to go past the end of the file and fails. Because of that lag, after reading the last valid token or line, fin.eof() is still false (especially when there is a trailing \n or whitespace). The loop enters one extra iteration, the read inside fails, and your loop body processes invalid/stale/zeroed data once too many times.
      <br>So we put the read directly in the while condition.
  2.  **`while (fin >> x)`** (whitespace-delimited tokens: numbers, words)
  3.  **`while (std::getline(fin, line))`** (full lines, stripping `'\n'`)
      <br>Both `>>` and `std::getline` return the stream itself, which converts to true only if that read actually succeeded and false as soon as EOF or a parse error hits, guaranteeing the loop body never runs on a failed read.

### 2.13 Debug basics

- **Compiler Warning Flags:**
  - `-Wall`: Turns on standard high-confidence warnings (uninitialized reads, missing return, `if (x = 5)` assignment-in-condition, unused locals). Despite the name, it does not turn on all GCC warnings.
  - `-Wextra`: Adds warnings -Wall skips — notably `-Wsign-compare` (comparing signed `int` with unsigned `std::size_t`) and unused function parameters.
  - `-Wshadow`: Not included in `-Wall` or `-Wextra`; warns when an inner variable/parameter shadows an outer one.

- **`-g`:** Does not add runtime checks or change program behavior; it embeds DWARF debug info (file/line mappings and variable names/types) into the binary so `gdb` and sanitizers report exact source lines instead of raw memory addresses.

- **Runtime Sanitizers:** Static compiler warnings cannot see runtime values — e.g., an out-of-bounds `v[idx]` or a signed overflow triggered by user input compiles with `0` warnings. Sanitizers instrument your binary with runtime checks (used during debugging/testing):
  1.  **UBSan** (`-fsanitize=undefined`): Catches Undefined Behavior in language operations — signed integer overflow (`INT_MAX + 1`), division by zero, bad bit shifts, null/unaligned access, and out-of-bounds on fixed C-style arrays (`int a[3]`). Misses heap buffer overflows (like `std::vector::operator[]`) and use-after-free.
  2.  **ASan** (`-fsanitize=address`): Guards heap, stack, and global memory with redzones — catching s`td::vector out-of-bounds (v[5])`, buffer overflows, use-after-free, and memory leaks. Misses signed integer overflow and division by zero.
  - You can combine both with `-fsanitize=undefined,address -g` (`-g` ensures the crash report prints exact file:line names instead of raw hex offsets).

- **`gdb`:** See [`gdb` Cheatsheet](##gdb_sheet) for a basic introduction. Extra:
  1.  **`s` vs `n` + `finish`:** `n` steps over a function call; `s` steps into it. If you accidentally `s` into `std::vector` internals (or have seen enough of a `callee`), `finish` runs until the current function returns and pauses back in the caller.
  2.  **`bt` + `frame <k>` + `info locals`:** `bt` prints numbered call-stack frames (`#0 current function`, `#1 caller`, `#2 main`). `frame 1` switches `gdb`'s inspection scope to frame `#1` so `p <var>` and info locals inspect the caller's local variables without leaving the breakpoint.
  3.  **Conditional Breakpoints (`b <line> if <cond>`):** Only pauses when `<cond>` is true (e.g., `b 19 if i == 12`), skipping tedious loop iterations. You can also add a condition to an existing breakpoint: `condition <bp_id> <cond>`.
  4.  **Watchpoints (`watch <var>`):**Pauses the program at the exact line where `<var>`'s value changes in memory. For a local variable, first pause inside that function (so the variable exists on the stack), then set watch `<var>,` then c. (info b lists both breakpoints and watchpoints; `d <id>` deletes one.)

---

## Random Bullshit Go (Copied and pasted AI response with slight tweak)
- `.cpp` (also `.cc`, `.cxx`): C++ implementation (source) files. You pass these to `g++ -c` to compile into `.o` files.

- `.h`: Header file (inherited from C). Contains declarations only. Used by both C and C++ projects.

- `.hpp` (also `.hh`, `.hxx`): C++-only header file. `.h` specifically for C++.

- `#include <name>`: searches system/compiler include directories only (skips your current folder). Use for standard library and installed third-party headers (`<iostream>`, `<cstdint>`).

- `#include "name"`: searches the current file's directory first, then falls back to system directories. Use for your own project headers (`"math_lib.h"`)

- What `<iostream>` and `<cstdint>` actually are: They are standard library header files stored in your compiler's system include directory on disk (on Ubuntu with `g++ 15`, inside `/usr/include/c++/15/`). They are plain text headers just like your `.h` files — the C++ standard library simply omits `.h` from its header names. Their compiled implementations live in `libstdc++`, which `g++` links automatically during the link step.

- <a id="limits">`std::numeric_limits<T> (#include <limits>)`</a> is a template utility that lets you ask the compiler for the exact limits of any numeric type `T` (`int, double, std::streamsize`, etc.). It is a bundle of ~20 different properties about type `T`, not a single number—so `::max()` picks which limit you want out of that bundle:
  - `::max()` → largest finite value
  - `::lowest()` → most negative finite value
  - `::min()` → smallest positive value (for floats; most negative for ints)
  - `::infinity()` → +∞ (for floats/doubles)
  - `::digits` / `::digits10` → bit / decimal-digit precision

### Stack vs. Heap (Physical Memory Model)
- **The Stack (Fast, Fixed-Size, Automatic LIFO Scratchpad):** Every function call pushes a stack frame onto a contiguous strip of RAM (~8 MB on Linux). Regular locals (`int x{5};`, `std::array<int, 4> a{};`) live directly inside that frame. Allocating/freeing just moves a CPU stack-pointer register (virtually instant), **but** sizes must be known at compile time, variables die at `}`, and huge arrays (e.g., `std::array<int, 10'000'000>`) cause a stack overflow.
- **The Heap / Free Store (Large, Runtime-Resizable Pool):** A large RAM pool managed by the allocator. Slightly slower to allocate than stack space, **but** size can change at runtime and hold huge data safely.
- **How `std::vector<T>` uses both:** The tiny control header (24 bytes on 64-bit Linux: pointer to heap buffer + `size` + `capacity`) lives on the **stack**, while the actual elements live contiguously on the **heap**. When the `std::vector` exits its `{}` block, its destructor automatically frees the heap buffer.
- _Contrast:_ `std::array<int, 4>` puts all 4 `int`s directly on the stack; `std::vector<int>(4)` puts a 24-byte handle on the stack pointing to 4 `int`s on the heap.

### Compiler, Object & Linker Flags Quick Reference

| Flag / Tool | Stage / Purpose | Example |
| :--- | :--- | :--- |
| `-E` | Run **preprocessor only** (outputs expanded source after `#include` / `#define`) | `g++ -E main.cpp -o /tmp/main.i` |
| `-S` | Stop after compilation — output **assembly** (`.s`) | `g++ -S main.cpp -o /tmp/main.s` |
| `-c` | Compile & assemble to **object file** (`.o`), **without linking** | `g++ -std=c++20 -Wall -Wextra -Wshadow -c ops.cpp -o /tmp/ops.o` |
| `-o <name>` | Specify the output filename (executable, `.o`, `.s`, or `.i`) | `g++ /tmp/ops.o /tmp/main.o -o /tmp/app` |
| `-l<lib>` | Link a library by short name (e.g., `-lm` links `libm`) | `g++ /tmp/main.o -lm -o /tmp/app` |
| `-L<dir>` | Add a directory path for the linker to search for `-l` libraries | `g++ /tmp/main.o -L/custom/lib -lmylib -o /tmp/app` |
| `objdump` | Inspect object/binary files (no flags prints help; e.g., `-d` disassembly, `-t` symbols) | `objdump -t /tmp/ops.o` |
| `#include <...>` | Search **compiler/system include directories** (`/usr/include`, `/usr/include/c++/...`, `-I` paths — **not** shell `$PATH`) | `#include <iostream>` |
| `#include "..."` | Search **relative to the current file's directory first**, then fall back to system include directories | `#include "ops.h"` |

---

## 3. Personal Gotchas & "Aha!" Moments

- **Gotcha 1:** On Linux GCC, `std::uint8_t` is defined under the hood as `unsigned char`. If you pass it directly to `std::cout`, it **treats it as a character glyph (ASCII)** rather than a number:

  ```cpp
  // Syntax snippet: casting a byte to display as a number
  #include <cstdint>
  #include <iostream>

  std::uint8_t byte_val{65};
  std::cout << byte_val << '\n';                    // Prints 'A' (ASCII 65)
  std::cout << static_cast<int>(byte_val) << '\n';  // Prints 65 (numeric)
  std::cout << +byte_val << '\n';                   // Prints 65 (unary + promotion)
  ```

- **Gotcha 2:** Pre- and Post-Increment Operators, they are best explained by an example as given below: (Understand both, but make a habit of using mostly one type)
  ```cpp
  int a{5};
  int b = ++a; // a is 6, b is 6
  int c = a++; // a is 7, c is 6
  ```

---

## 4. C++ Jargon & Symbols Glossary

- `::` (Scope Resolution Operator): Tells the compiler which namespace or class to look inside (e.g., `std::cout`).
- `<<` (Stream Insertion): Data flows left into the stream.
- `>>` (Stream Extraction): Data flows right into the variable.
- `\n` vs `std::endl`: Prefer `\n`; `std::endl` forces an expensive buffer flush.
