# Digital Logic, Number Systems & Simulators Notes (Phase 3: Block 1)

Notebook, hardware mental models, and quick references for `DG-01..06`, `SIM-01`, and `EM-01`.

---

## 1. Quick Reference & Cheat Sheet

- **Number Base Grouping & C++ Prefixes:**
  - **Binary (`0b...` in C++):** Base 2 (`0, 1`). 1 hex digit = **4 bits** (nibble); 1 octal digit = **3 bits**.
  - **Octal (`0...` in C++):** Base 8 (`0..7`). Group integer bits **right-to-left** in 3s.
  - **Hexadecimal (`0x...` in C++):** Base 16 (`0..9, A..F`). Group integer bits **right-to-left** in 4s.

- **$n$-Bit Integer Ranges:**
  - **Unsigned:** $[0,\; 2^n - 1]$ (e.g., 8-bit: $0$ to $255$; 32-bit: $0$ to $4,294,967,295$)
  - **Signed (Two's Complement):** $[-2^{n-1},\; 2^{n-1} - 1]$ (e.g., 8-bit: $-128$ to $+127$; 32-bit: $-2,147,483,648$ to $+2,147,483,647$)

- **Essential Boolean Laws:**
  - **De Morgan:** $(A + B)' = A' \cdot B'$ and $(A \cdot B)' = A' + B'$ *(break the bar, flip the sign)*
  - **Identity & Null:** $A + 0 = A$, $A \cdot 1 = A$, $A + 1 = 1$, $A \cdot 0 = 0$
  - **Complement:** $A + A' = 1$, $A \cdot A' = 0$, $(A')' = A$
  - **Distributive:** $A(B + C) = AB + AC$ and $A + BC = (A + B)(A + C)$
  - **Absorption & Redundancy:** $A + AB = A$, $A(A + B) = A$, $A + A'B = A + B$

- **Basic 2-Input Gate Summary:**
  - **AND (`A·B`):** `1` only when both inputs are `1`.
  - **OR (`A+B`):** `1` when at least one input is `1`.
  - **NAND (`(A·B)'`):** `0` only when both inputs are `1`.
  - **NOR (`(A+B)'`):** `1` only when both inputs are `0`.
  - **XOR (`A⊕B`):** `1` when inputs differ ($A \neq B$, i.e., $A'B + AB'$).
  - **XNOR (`(A⊕B)'`):** `1` when inputs match ($A = B$, i.e., $AB + A'B'$).

---

## 2. Core Concepts & Hardware Models

### 2.1 Number Systems & Base Conversions (`DG-01`)

- **Positional Weights:** In base $b$, digits left of the point carry weights $b^0, b^1, b^2, \dots$; digits right of the point carry negative-power weights $b^{-1}, b^{-2}, b^{-3}, \dots$.
  - _Example (Decimal fractional $\to$ Binary):_ $29.625_{10} = (16 + 8 + 4 + 0 + 1) + (0.5 + 0.125) = (2^4 + 2^3 + 2^2 + 2^0) + (2^{-1} + 2^{-3}) = 11101.101_2$.
- **Binary $\leftrightarrow$ Octal / Hex Grouping:**
  - Because $8 = 2^3$ and $16 = 2^4$, conversions between binary, octal, and hex need zero decimal division—only bit grouping starting **from the binary point / LSB (right-to-left for integers)**:
    - _Example (`101101110101_2`):_
      - Hex (4-bit chunks): `1011 0111 0101` $\to$ `B75_{16}`
      - Octal (3-bit chunks): `101 101 110 101` $\to$ `5565_8`
    - _Example (Padding LSB-first):_ `1011011_2` $\to$ pad left to `001 011 011` $= 133_8$ (never pad on the right of an integer).

### 2.2 Boolean Algebra & Basic Gates (`DG-04`, Basic `DG-05`)

- **Algebraic Simplification Pattern:** Expand or invert with De Morgan first, then factor common literals to trigger $X + X' = 1$ or $1 + Y = 1$.
  - _Example:_
    $$W = (A + B)' + A' \cdot B = A' \cdot B' + A' \cdot B = A'(B' + B) = A' \cdot 1 = A'$$
- **Gate Roles:**
  - **NOR** is strict all-zeros detection (`1` iff both inputs are `0`).
  - **XOR** is 1-bit inequality / modulo-2 addition ($0 \oplus 0 = 0$, $0 \oplus 1 = 1$, $1 \oplus 0 = 1$, $1 \oplus 1 = 0$).

### 2.3 Unsigned vs. Signed Integers & Two's Complement (`DG-02` Part 1)

- **Same Bits, Different MSB Weight:** Digital registers store raw flip-flop states (`0`/`1`) with no built-in sign tag.
  - **Unsigned ($n$-bit):** Every bit $i \in [0, n-1]$ has positive weight $+2^i$, giving range $[0, 2^n - 1]$.
  - **Two's Complement ($n$-bit):** Lower bits $0 \dots n-2$ keep positive weights $+2^i$, while the **MSB (bit $n-1$) has negative weight $-2^{n-1}$**, giving range $[-2^{n-1}, 2^{n-1} - 1]$.
  - Because all $n-1$ lower bits sum to at most $2^{n-1} - 1$, the negative MSB dominates whenever it is `1`. There is only **one zero** (`0000...0`), leaving one extra negative value (`-2^{n-1}`).

- **Why Hardware Uses Two's Complement (Single Adder Circuit):**
  - Flipping all bits of $x$ gives $\sim x$ such that:
    $$x + (\sim x) = 111\dots1_2 = -1$$
    *(Why: $-2^{n-1} + (2^{n-1} - 1) = -1$.)*
  - Adding `1` gives:
    $$x + (\sim x + 1) = 0 \pmod{2^n} \implies -x \equiv (\sim x + 1) \pmod{2^n}$$
  - **Hardware payoff:** Subtraction becomes $A - B = A + (\sim B + 1)$. The CPU needs **no separate subtractor circuit**—a single binary adder handles unsigned addition, signed addition, and subtraction (by inverting $B$ and setting carry-in $= 1$).

- **Contrasting 4-Bit Examples (MSB weight $= -8$ signed, $+8$ unsigned):**

  - `0101_2`: Unsigned $= 5$; Signed $= 0(-8) + 4 + 0 + 1 = +5$. Negation: `~0101 + 1 = 1010 + 1 = 1011_2` $= -8 + 2 + 1 = -5$.

  - `1111_2`: Unsigned $= 15$; Signed $= -8 + 4 + 2 + 1 = -1$.

  - `1000_2` (**`INT_MIN` asymmetry trap**): Unsigned $= 8$; Signed $= -8$.
    - Why $+8$ doesn't exist: 4 bits have 16 patterns total (`0` takes 1, `+1..+7` take 7, `-8..-1` take 8).
    - Negating `1000`: `~1000 + 1 = 0111 + 1 = 1000_2` — the carry ripples into the MSB (`-8`), because $+8 \equiv -8 \pmod{16}$.
    - In C++, negating `INT_MIN` on a signed type is **Undefined Behavior** (caught by UBSan).

### 2.4 Zero Extension, Sign Extension & Integer Promotion (`DG-02` Part 2)

- **No Runtime Metadata:** RAM stores only raw bits (e.g., `11111011`). Whether `11111011` means `251` (`uint8_t`) or `-5` (`int8_t`) is purely a compile-time rule telling the compiler how to weight the MSB.

- **Widening an $m$-bit integer to $n$ bits ($n > m$):**
  - **Zero Extension (Unsigned):** Pads all upper bits with **`0`** (`uint8_t{251}` $\to$ `uint16_t`: `00000000 11111011` = `251`).
  - **Sign Extension (Signed):** Replicates the **MSB (sign bit)** into every upper bit so negative numbers preserve their value (`int8_t{-5}` $\to$ `uint16_t`: `11111111 11111011` = `65531` if interpreted unsigned, or `-5` if `int16_t`).
  - **Narrow-Signed $\to$ Wide-Unsigned Trap:** `static_cast<std::uint16_t>(std::int8_t{-5})` **sign-extends** first (`65531`). Cast to `std::uint8_t` before widening to zero-extend the raw byte (`251`).

- **Integer Promotion Trap on `~` (8-bit $\to$ 32-bit `int`):**
  - In C++, arithmetic (`+`) and bitwise (`~`) operators promote any integer narrower than `int` (`int8_t`, `uint8_t`) to **32-bit signed `int`** first.
  - Thus `~std::uint8_t{251} + 1` flips all 32 bits of `0x000000FB` $\to$ `0xFFFFFF04 + 1 = 0xFFFFFF05` (`-251`), requiring an explicit `static_cast<std::uint8_t>(...)` to truncate back to 8 bits (`5`).

### 2.5 Bitwise Operators, Bitmasks & Shift Traps in C++ (`DG-03`)

- **Column-Wise Bit Operators:** `&` (AND: filter/clear), `|` (OR: force ON), `^` (XOR: selective flip), `~` (NOT: invert all promoted bits), `<<` (left shift), `>>` (right shift).
  - Binary literals use `0b` (`0b0000'1010`), where `'` is a compiler-ignored digit separator.
  - Bit indices start at `0` on the right (LSB, weight $2^0$).

- **The 4 Register Bitmask Idioms (targeting bit $k$):**
  - **Set bit $k$:** `reg |= (1u << k);`
  - **Clear bit $k$:** `reg &= ~(1u << k);`
  - **Toggle bit $k$:** `reg ^= (1u << k);`
  - **Test bit $k$:** `(reg & (1u << k)) != 0` *(never compare `== 1` for $k > 0$, because `reg & (1u << 4)` evaluates to `16`, not `1`!)*

- **Circular Rotation (`ROL`/`ROR`):** Standard `<<`/`>>` discard shifted-out bits. To wrap 8-bit `x` left by $k \in (0, 8)$: `static_cast<std::uint8_t>((x << k) | (x >> (8 - k)))`, or use C++20 `std::rotl` / `std::rotr` (`<bit>`).

- **Right Shift (`>>`) Modes:**
  - **Logical Right Shift (`unsigned`):** Pads `0`s from the left (`uint8_t{0b1000'0000} >> 1` $\to$ `0b0100'0000`).
  - **Arithmetic Right Shift (`signed` in C++20):** Copies the sign bit (MSB) downward, rounding toward $-\infty$ (`int8_t{-5} >> 1 == -3`, whereas `-5 / 2 == -2`).

- **C++20 Shift Rules & UB:**
  - Shifting by a **negative count** (`x << -1`) or by **$\ge$ promoted bit width** (`uint32_t{1} << 32`) is **UB** (on x86, raw `shl` masks counts mod 32 so `1u << 32` silently produces `1` without UBSan).
  - In **C++20**, left-shifting a signed value (including `1 << 31` $\to$ `INT32_MIN` and `-1 << 1` $\to$ `-2`) is well-defined modular two's complement *as long as the shift count is in `[0, width - 1]`* (unlike C++17 where negative LHS was UB).

### 2.6 NAND & NOR Universality (`DG-05`)

- **Why Universal Gates Matter:** `NAND` and `NOR` are *functionally complete*—every Boolean function can be built from **only NAND** or **only NOR** gates. In CMOS silicon, `NAND`/`NOR` are native 4-transistor inverting gates (smaller/faster than 6-transistor `AND`/`OR`).

- **NAND-Only Constructions (`NAND(X, Y) = (X · Y)'`):**
  - **`NOT(A)` (`1` NAND):** `NAND(A, A)`
  - **`AND(A, B)` (`2` NANDs):** `NOT(NAND(A, B))`
  - **`OR(A, B)` (`3` NANDs):** `NAND(NOT(A), NOT(B))` *(De Morgan: $(A'B')' = A + B$)*
  - **`XOR(A, B)` (`4` NANDs):** Let $T = \text{NAND}(A, B)$, $U = \text{NAND}(A, T)$, $V = \text{NAND}(B, T)$, then $\text{NAND}(U, V) = A'B + AB'$.

- **NOR-Only Constructions (`NOR(X, Y) = (X + Y)'`):**
  - **`NOT(A)` (`1` NOR):** `NOR(A, A)`
  - **`OR(A, B)` (`2` NORs):** `NOT(NOR(A, B))`
  - **`AND(A, B)` (`3` NORs):** `NOR(NOT(A), NOT(B))` *(De Morgan: $(A' + B')' = A \cdot B$)*
  - **`XNOR(A, B)` (`4` NORs) & `XOR(A, B)` (`5` NORs):** Let $T = \text{NOR}(A, B)$, $U = \text{NOR}(A, T) = A'B$, $V = \text{NOR}(B, T) = AB'$; then $W = \text{NOR}(U, V) = (A'B + AB')' = \text{XNOR}$, and $\text{NOR}(W, W) = \text{XOR}$.

- **Bubble-Pushing (`AND-OR` $\to$ `NAND-NAND`):** Placing inverting bubbles on `AND` outputs and matching bubbles on `OR` inputs cancels out ($X'' = X$) and converts a two-level Sum-of-Products (`AND-OR`) circuit directly into `NAND-NAND` with the same gate count (just invert any bare input wire bypassing the `AND` stage).

### 2.7 Half Adder, Full Adder & Ripple-Carry Adder (`DG-06`)

- **Half Adder (`A, B` $\to$ `Sum, Carry`):**
  - Adds two 1-bit inputs (`Sum = A ^ B`, `Carry = A · B`).
  - Cannot be used for bit $i > 0$ (or `A - B` at bit `0`) because it has no `Cin` input pin.

- **Full Adder (`A, B, Cin` $\to$ `Sum, Cout`):**
  - Built from two Half Adders + one `OR` gate (`5` gates total):
    1. `HA1(A, B)` $\to$ `S1 = A ^ B`, `C1 = A · B` *(carry out to $2^1$ column)*
    2. `HA2(S1, Cin)` $\to$ `Sum = S1 ^ Cin`, `C2 = S1 · Cin` *(carry out to $2^1$ column)*
    3. `Cout = C1 | C2 = (A · B) + ((A ^ B) · Cin)`
  - `C1` and `C2` are mutually exclusive (when `A=1, B=1`, `C1=1` and `S1=0`, forcing `C2=0`), so `OR` combines them cleanly without overflow.
  - Inside one `FA`, `Cin` enters from column $i-1$ (weight $2^i$), while `C1` and `C2` leave to column $i+1$ (weight $2^{i+1}$).

- **$n$-Bit Ripple-Carry Adder & Delay:**
  - Chains $n$ Full Adders by wiring `Cout[i]` $\to$ `Cin[i+1]` (physical column wiring performs the 1-bit shift).
  - **Subtraction Reuse:** Setting `Cin0 = 1` and inverting `B` computes `A - B = A + ~B + 1` on the exact same circuit.
  - **Carry Propagation Delay ($O(n)$):** Worst-case carry (e.g., `1111 + 0001`) must ripple sequentially from bit `0` through bit $n-1$ ($\approx 2n$ carry gate delays).

- **Unsigned Carry vs. Signed Overflow (`C_n` vs. `C_{n-1} ^ C_n`):**
  - **Unsigned overflow:** `C_n == 1` (sum $\ge 2^n$).
  - **Signed overflow:** `C_{n-1} ^ C_n == 1` (carry *into* MSB $\neq$ carry *out* of MSB). The only ways `C_{n-1} != C_n` occur are `(+pos)+(+pos)` flipping negative (`C_{n-1}=1, C_n=0`) or `(-neg)+(-neg)` flipping positive (`C_{n-1}=0, C_n=1`).
  - Example (`8`-bit): `255 + 1` gives `sum=0, C8=1, C7^C8=0` (unsigned overflow, valid signed `-1 + 1 = 0`); `100 + 50` gives `sum=150 (-106), C8=0, C7^C8=1` (valid unsigned, signed overflow).

### 2.8 CircuitVerse Simulation (`SIM-01`)

- **Hierarchy Built (`block_1/SIM1.cv`):** `basic gates and XOR` (including 4-NAND `XOR`) $\to$ `HalfAdder` $\to$ `FullAdder` (`HA1` + `HA2` + `OR`) $\to$ `4-Bit Ripple-Carry Adder` (`FA0..FA3` + `V = C3 ^ C4`).
- **Live Subtraction Proof:** `0101 + 1100` (`~0011`) with `Cin = 1` yielded `S = 0010` (`2`), `C4 = 1`, `V = 0`.
- **Artifact Rule (`06` §3):** Always keep share link + screenshot + exported `.cv` file locally (not only on CircuitVerse's cloud).

### 2.9 Wokwi Embedded Blink (`EM-01`)

- **Bare-Metal Execution (`setup()` + `loop()`):** Embedded MCUs have no OS to exit to; Arduino supplies a hidden `main()` calling `setup()` once and `loop()` forever.
- **GPIO Control:** `pinMode(pin, OUTPUT)` sets pin direction (`OUTPUT` vs default `INPUT`), while `digitalWrite(pin, HIGH/LOW)` drives `5 V` / `0 V`. `delay(ms)` blocks execution for `ms` milliseconds.
- **LED Polarity & Current-Limiting Resistor:**
  - Current flows **Anode (`+` / `A`) $\to$ Cathode (`-` / `C`)** only; reversing leads keeps the LED dark.
  - Because a forward-biased red LED drops a fixed $V_f \approx 2\text{ V}$, a series resistor (`220 Ω`) is mandatory to limit loop current via Ohm's Law + KVL: $I = (5\text{ V} - 2\text{ V}) / 220\;\Omega \approx 13.6\text{ mA}$ (safely below the ~`20 mA` LED and `40 mA` pin limits; removing it causes overcurrent failure).
- **Verified Wokwi Project:** `https://wokwi.com/projects/484870765921809409` (Pin `8` $\to$ `220 Ω` $\to$ LED `A`/`C` $\to$ `GND`, `500 ms` blink).

---

## 3. Personal Gotchas & Traps

- **Integer bit-grouping direction:** Octal/hex grouping of an integer always starts from the **right (LSB)** and pads `0`s on the left—never pad on the right.
- **`INT_MIN` negation asymmetry:** Signed ranges have one more negative number than positive (`-128..127` for `int8_t`). In modular hardware, `~INT_MIN + 1 == INT_MIN`; in C++, `-INT_MIN` is signed overflow **UB**.
- **Integer promotion before `~` and shifts:** `uint8_t` promotes to 32-bit signed `int` before `~`, `<<`, or `>>` runs (`uint8_t{1} << 8 == 256`, not `0`).
- **Bitwise `~` on `bool` (`-Wbool-operation`):** `~(true)` promotes `bool` (`1`) to 32-bit `int` and flips all bits to `-2` (which converts right back to `bool` `true`!). Always use logical `!` on `bool`.
- **C++ `^` vs. exponentiation:** `2 ^ i` is bitwise XOR (`2 ^ 1 == 3`), **not** $2^i$—use `(1u << i)` for bit masks.
- **Bitmask helper parameter types:** Passing `uint8_t` into a `bool` parameter collapses non-zero bytes to `1` *before* masking; keep mask helpers taking `std::uint8_t` (or use `&` directly).
- **Bitwise vs. comparison precedence:** `==` and `!=` bind tighter than `&`, `|`, `^`. Always parenthesize `(reg & mask) != 0`.
- **Bitwise `&` vs. logical `&&`:** `0b0100 & 0b0010 == 0`, whereas `0b0100 && 0b0010 == 1` (`true`).
- **`std::cout << uint8_t`:** Prints an ASCII char (`M-{`, `^E`) instead of a number; use `+u` or `static_cast<int>(u)`.
- **NOR vs. NAND inversion:** NOR outputs `1` *only* when both inputs are `0` (not when "at least one input is `0`"); NAND outputs `0` *only* when both inputs are `1`.

---

## 4. Digital Logic Jargon & Symbols Glossary

- **MSB / LSB:** Most Significant Bit (leftmost, highest weight or sign weight $-2^{n-1}$) / Least Significant Bit (rightmost, weight $2^0 = 1$).
- **Two's Complement:** Signed integer encoding where the MSB carries weight $-2^{n-1}$ and negation is `~x + 1`.
- **UB (Undefined Behavior):** C++ rule where illegal operations (like signed overflow) allow the compiler/runtime to produce arbitrary results or crash.
