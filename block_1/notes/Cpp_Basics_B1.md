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

---

## 2. What Actually Clicked: Python to C++ Mental Shift

### 2.1 The Core Execution & Machine Model

- **Output:** `<<` pushes data to stream; no auto-newline like in Python.
  - **Python Equivalent `print()`:** `print("Hello")`
  - *Syntax:*
    ```cpp
    std::cout << "Hello\n";
    ```
- **Input:** `>>` extracts and converts directly to variable type because the data type is predefined. NOTE: `cin` automatically skips the leading whitespace so `10 20` is equivalent to `10` enter `20`.
  - **Python Equivalent `input()`:** `x = int(input())`
  - *Syntax:*
    ```cpp
    int x{};
    std::cin >> x;
    ```
- **Blocks:** In cpp whitespace is ignored by the compiler.
  - **Python Equivalent Blocks:** 4-space indentation with `:`
  - *Syntax:*
    ```cpp
    {
        // statements
    }
    ```
- **Statements:** Semicolon `;` terminated. Every expression statement requires `;`.
  - **Python Equivalent Statements:** Newline terminated.
- **Typing:** Static. Type is fixed at compile-time; memory is allocated directly.
  - **Python Equivalent Typing:** Dynamic (`x = 5`).
  - *Syntax:*
    ```cpp
    int x{5};
    ```
- **Quotes:** In cpp `'` and `"` are different data types. `'` are char while `"` are string. In cpp char data type is a single character (1 byte), e.g., `'2'`, `'4'`, `'Z'`, etc. While strings are a sequence/array of multiple characters.
  - **Python Equivalent Quotes:** Both `'` and `"` are same data type, i.e., string (`'hello'` == `"hello"`).

### 2.2 Variables, Immutability, Data Types & Fixed-Width Integers

- **Variable initialization:** Static and several methods to assign. In Modern C++ `{}` brace initialization is prevalent bcz it raises a compile time error if the value inside it doesn't match the data type defined. Like `int x = 4.8;` truncated 4.8 to 4; while `int x{4.9};` raises a compile time error to tell changing the value or data type.
  - **Python Equivalent Initialization:** Dynamic, done through assignment operator (`x = 5`).
  - *Syntax:*
    ```cpp
    int x{5};   // direct brace init
    int y{};    // value init (0)
    ```

- **Constants:** Enforced through two ways:
  - **`const`**: Runtime or compile time constant. Once initialized, it can never change. You can initialize it from inputs like cin.
  - **`constexpr`**: Compile time constant. Must be defined before the compilation occurs.
  - **Python Equivalent Constants:** No run time compulsion, only practice/convention (`PI = 3.14`).
  - *Syntax:*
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
  *(u means unsigned, positive numbers only)*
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
  - *Example:*
    ```cpp
    int a{5};
    int b = ++a; // a is 6, b is 6
    int c = a++; // a is 7, c is 6
    ```

### 2.5 Conditionals & Switch Case

- **Conditionals:** In cpp we have `if`, `else if`, and `else`, and the boolean expression must be enclosed in parentheses `(...)`, and in place of `:` & indentation we have curly brackets `{...}` in which the body for each block is present.
  - **Python Equivalent Conditionals:** `if-elif-else`, where the boolean expression is open, and for the body of `if`/`elif`/`else` we use `:` and indentation.
  - *Example:*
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
  > ***The `break;` line must be present otherwise, the execution will fall in the next case regardless of whether the label matches or not!***
  - **Python Equivalent Switch:** `match / case` (added in Python 3.10, does not fall through).
  - *Example:*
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
  - *Example:*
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
  - `continue;`: Moves directly to the end of the loop body. *In a `for` loop, `continue` jumps to the increment statement (`++i`) before re-evaluating the condition.*
  - **Python Equivalent:** `break` and `continue`.

### 2.7 Functions

- **Functions:** They have reusable chunk of code. Can be called according to use. (If you don't know function you are doomed). 
  - *Syntax*:
    ```
    <data_type> <name_of_function> (<arguments>) {
      <body>
    }
    ```
  - *Example*:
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
  - *Parameters* are the variables in the function header (or in the declaration) (`int n`). *Arguments* are the values/expressions you pass when called (`factorial(5)`).
  - `void` functions return nothing and can exit early with bare `return;`. Non-void functions **must** return a value on every possible execution path (falling off the end without `return` is Undefined Behavior in C++).
  - Calling `foo(x)` copies `x`'s value into a new parameter variable in foo's stack frame, i.e., in the "function's namespace" (or local scope) a new variable x is created which has the value of `x`. Changing the value of `x` within the function never changes the variable outside.


### 2.8 Modularity, Build Tooling  [PARKED / INCOMPLETE — CPP-08B]

- **`.h`, Header Files:** These files have the declaration/signature of the functions/objects that the module provides, no definitions. These act as an interface to `#include` the module, without exposing the whole module.  
  These are imported in `""` like `#include "utilis.h"` to tell that these are developer defined.

- **Why `.h` Files?:** In C+= the compiler copy and pastes (the linker links their `.o` files) the whole module that is included into the file (`main.cpp`). So if both the module and main files can have 2 copies of the same function, resulting in no compilation as the compiler aborts with `multiple definition of 'square(int)'`.   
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
  ***Path 1 (Including `.cpp` file)***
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
  ***Path 2 (Including `.h` file)***
    2. Both `main.cpp` and `helper.cpp` do `#iclude "mathlib.h"` header file and not the `mathlib.cpp` file. Now both `main` and `helper` have the declaration of `square_int` from the `.h` file. 
    3. Since the definition is in `mathlib.cpp`, so when the linker tries to link them it only sees the declaration, and not the definition, hence it can link the files successfully.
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

- **`Include Guards (#ifndef / #define / #endif vs #pragma once)`:** `.h` were to protect from importing `.cpp` so only one definition of objects

### 2.9 X

- **``:** 

- **``:** 

- **``:** 

- **``:** 

- **``:** 


#### Random Bullshit Go (Copied and pasted AI response with slight tweak)
- `.cpp` (also `.cc`, `.cxx`): C++ implementation (source) files. You pass these to `g++ -c` to compile into `.o` files.

- `.h`: Header file (inherited from C). Contains declarations only. Used by both C and C++ projects.

- `.hpp` (also `.hh`, `.hxx`): C++-only header file. `.h` specifically for C++.

- `#include <name>`: searches system/compiler include directories only (skips your current folder). Use for standard library and installed third-party headers (`<iostream>`, `<cstdint>`).

- `#include "name"`: searches the current file's directory first, then falls back to system directories. Use for your own project headers (`"math_lib.h"`)

- What `<iostream>` and `<cstdint>` actually are: They are standard library header files stored in your compiler's system include directory on disk (on Ubuntu with `g++ 15`, inside `/usr/include/c++/15/`). They are plain text headers just like your `.h` files — the C++ standard library simply omits `.h` from its header names. Their compiled implementations live in `libstdc++`, which `g++` links automatically during the link step.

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
