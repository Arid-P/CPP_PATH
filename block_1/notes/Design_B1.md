# Design: Build 1 — Binary Adder (C++ & CircuitVerse)

*Transcribed from Ari's `SD-01` design interview (`2026-12-31`, `CMAIN` write exception).*

---

## 1. Purpose
The C++ program reads two binary strings (`A`, `B`) and an optional initial carry (`Cin`) from `std::cin`, then adds them bit-by-bit manually without any built-in binary-to-integer conversion. It serves as the software counterpart to the 4-bit hardware ripple-carry adder in `block_1/SIM1.cv` for 20-case cross-verification.

---

## 2. Inputs / Outputs
- **Sequential Prompts (`std::cin` line input):**
  1. `"Enter the first binary:"` $\rightarrow$ `A` (compulsory)
  2. `"Enter the second binary:"` $\rightarrow$ `B` (compulsory)
  3. `"Optional: Any initial carry:"` $\rightarrow$ `Cin` (optional)
- **Input Rules:**
  - `A` and `B` are arbitrary-width binary strings (`'0'` and `'1'`, with optional leading `"0b"` prefix stripped on read).
  - Bit order is **MSB-first**: index `0` is $A_{n-1}$ (MSB) and index `n - 1` is $A_0$ (LSB).
  - If `A` and `B` have different lengths, the shorter string is left-padded with `'0'`s up to $n = \max(\text{len}(A), \text{len}(B))$; both strings are treated as raw $n$-bit patterns (no two's-complement sign extension during padding).
  - `Cin` accepts `""` (empty Enter) or `"0"` as `false` (`0`), `"1"` as `true` (`1`), and rejects anything else.
- **Outputs:**
  1. `n`-bit sum string (`S_{n-1} ... S_0`, MSB-first).
  2. Carry-out / unsigned overflow flag (`C_n`, equal to `C4` when $n = 4$).
  3. Signed two's-complement overflow flag (`V = C_n ^ C_{n-1}`).

---

## 3. Combinational Logic, States & Truth Table
- **Combinational vs. Loop State:** The adder is combinational overall (no persistent state between independent runs). Inside the `n`-bit loop, `carry_in` carries the intermediate carry state from column $i = 0$ (LSB, string index `n - 1`) up to column $i = n - 1$ (MSB, string index `0`).
- **Full Adder Truth Table (1-bit stage):**

| `A` | `B` | `Cin` | `Sum = (A ^ B) ^ Cin` | `Cout = (A & B) \| ((A ^ B) & Cin)` |
| :-: | :-: | :---: | :-------------------: | :---------------------------------: |
| `0` | `0` |  `0`  |          `0`          |                 `0`                 |
| `0` | `0` |  `1`  |          `1`          |                 `0`                 |
| `0` | `1` |  `0`  |          `1`          |                 `0`                 |
| `0` | `1` |  `1`  |          `0`          |                 `1`                 |
| `1` | `0` |  `0`  |          `1`          |                 `0`                 |
| `1` | `0` |  `1`  |          `0`          |                 `1`                 |
| `1` | `1` |  `0`  |          `0`          |                 `1`                 |
| `1` | `1` |  `1`  |          `1`          |                 `1`                 |

- **N-bit Equations (where $C_i$ is the carry-in to column $i$, with $C_0 = \text{Cin}$):**
  - $\text{Sum}_i = (A_i \oplus B_i) \oplus C_i$
  - $C_{i+1} = \text{Cout}_i = (A_i \land B_i) \lor ((A_i \oplus B_i) \land C_i)$
  - $\text{Unsigned overflow} = C_n$
  - $\text{Signed overflow } (V) = C_n \oplus C_{n-1}$
- **Loop Execution & MSB Capture:**
  - Pre-initialize result `num` as `n` `'0'` characters (`std::string(n, '0')`).
  - Walk `std::size_t i` from `n - 1` down to `0` (`n >= 1` guaranteed by `get_binary()`).
  - Read bits directly via `char` comparison (`== '0'` / `'1'`) and write `'0'` / `'1'` back to `num[i]`.
  - At `i == 0` (MSB): `carry_in` holds $C_{n-1}$ and `full_adder` returns `carry` ($C_n$). Compute `unsigned_overflow = carry` and `signed_overflow = carry_in ^ carry`, then `break` (preventing `std::size_t` underflow on `--i`).

---

## 4. Modules and Interfaces
Single `.cpp` source file under `block_1/src/` (reusing gate helpers, `half_adder`, and `full_adder` from `block_1/src/adder_lab.cpp`, pass-by-value only):

- `bool xor_(std::uint8_t a, std::uint8_t b)` / `and_` / `or_` — 1-bit gate primitives (`bool_xor`/`bool_and`/`bool_or` naming optional).
- `std::array<bool, 2> half_adder(bool a, bool b)` — returns `{sum, carry}`.
- `std::array<bool, 2> full_adder(bool a, bool b, bool carryin)` — composes two `half_adder` calls + `or_`; returns `{sum, cout}`.
- `std::string get_binary()` — takes no parameters; prints generic prompt, loops until a valid non-empty binary string (with optional `"0b"` stripped) is entered, returns the clean `'0'`/`'1'` string.
- `bool get_cin()` — takes no parameters; loops until `""`, `"0"`, or `"1"` is entered, returns `false` or `true`.
- `std::array<std::string, 3> add_binary(std::string num1, std::string num2, bool carry_in_naught)` — left-pads shorter input with `'0'`s, runs the `n`-bit ripple-carry loop, returns `{num, unsigned_overflow, signed_overflow}`.
- `int main()` — calls `get_binary()` twice, calls `get_cin()` once, passes all three by value to `add_binary()`, and prints `Sum`, `C_n`, and `V`.

---

## 5. Constraints
- **Time Complexity:** $O(n)$ where $n = \max(\text{len}(A), \text{len}(B))$.
- **Space Complexity:** $O(n)$ for the padded operand copies (`num1`, `num2`) and result string (`num`), returned via fixed-size `std::array<std::string, 3>`.
- **No Built-in Conversion:** No `std::stoi(..., 2)`, `std::bitset`, or `std::from_chars`; arithmetic operates bit-by-bit on `'0'`/`'1'` characters.
- **Block 1 C++ Boundary:** Pass-by-value only (no `&` / `const &`, deferred to Block 2 `CPP-14`; no `struct`, deferred to `CPP-17`).
- **Hardware Parity:** `block_1/SIM1.cv` is fixed at `4` bits (`A0..A3`, `B0..B3`, `Cin` $\rightarrow$ `S0..S3`, `C4`, `V`), so cross-verification cases resolve to `4`-bit operands.

---

## 6. Failure Modes and Handling
- **Empty string (`""`) for `A` or `B`:** Rejected in `get_binary()` and re-prompted before `add_binary()` is ever called (also prevents `n - 1` underflow on `std::size_t`).
- **Invalid characters (`"102"`, `"abc"`, `"-101"`, `" 010"`):** Rejected in `get_binary()` and re-prompted.
- **Bare or malformed `"0b"` prefix (`"0b"`, `"1b01"`, `"0bb1"`):** `get_binary()` only strips `"0b"` when index `0 == '0'`, index `1 == 'b'`, and at least one bit remains after `.substr(2)`; remaining characters must be strictly `'0'` or `'1'`.
- **Invalid `Cin` (`"2"`, `"abc"`, `"00"`):** Rejected in `get_cin()` and re-prompted until `""`, `"0"`, or `"1"`.
- **Mismatched input lengths:** Left-padded with `'0'`s to match the longer string.
- **Leading zeros:** Preserved (not stripped), allowing fixed-width inputs like `"0010"` or `"0000"`.
- **Unsigned/Signed Overflow:** Treated as valid wrapped $n$-bit results; surfaced via `C_n` and `V` output flags rather than crashing or throwing errors.

---

## 7. Tradeoffs Considered
1. **Arbitrary-width + left `'0'`-padding vs. fixed `4`-bit rejection:** Chose arbitrary-width with left `'0'`-padding so the program is versatile and extends to any bit width while still matching `4`-bit `SIM1.cv` inputs when 4-bit (or shorter) operands are entered.
2. **Pre-sized `std::string(n, '0')` + direct index assignment vs. `bit + result` concatenation:** Chose pre-sizing `num` to length `n` and assigning `num[i]` directly—cleaner to manage and avoids repeated string reallocation/copying ($O(n^2)$) across bits.
3. **Single `.cpp` file vs. multi-file `.hpp`/`.cpp`:** Chose a single `.cpp` file because the program scope is small and self-contained.

---

## 8. Test Plan (20 `SIM1.cv` Parity Cases + Length/Input Edge Checks)

### Part A — 20 Cases Cross-Verified 1-to-1 Against `block_1/SIM1.cv` (`4`-bit RCA)

| # | `A` (C++ input $\rightarrow$ 4-bit) | `B` (C++ input $\rightarrow$ 4-bit) | `Cin` | Expected `S3..S0` | `C4` (Unsigned Ovf) | `V` (Signed Ovf) | Category |
| :-: | :--- | :--- | :-: | :---: | :-: | :-: | :--- |
| 1 | `0000` | `0000` | `0` | `0000` | `0` | `0` | Zero + Zero |
| 2 | `0000` | `0000` | `1` | `0001` | `0` | `0` | Zero + Zero + `Cin=1` |
| 3 | `0011` | `0100` | `0` | `0111` | `0` | `0` | Normal (`3 + 4`) |
| 4 | `0011` | `0011` | `0` | `0110` | `0` | `0` | Normal w/ internal ripple (`3 + 3`) |
| 5 | `0111` | `0111` | `0` | `1110` | `0` | `1` | Boundary `+7 + +7` (`V=1`, `C4=0`) |
| 6 | `0100` | `0011` | `1` | `1000` | `0` | `1` | Signed overflow via `Cin=1` (`4+3+1`) |
| 7 | `1000` | `1000` | `0` | `0000` | `1` | `1` | Boundary `-8 + -8` (`C4=1`, `V=1`) |
| 8 | `1101` | `1110` | `0` | `1011` | `1` | `0` | Neg + Neg in range (`-3 + -2 = -5`) |
| 9 | `1011` | `1010` | `0` | `0101` | `1` | `1` | Neg + Neg overflow (`-5 + -6`) |
| 10 | `1101` | `0101` | `0` | `0010` | `1` | `0` | Neg + Pos (`-3 + +5 = +2`) |
| 11 | `1111` | `0001` | `0` | `0000` | `1` | `0` | Neg + Pos = 0 (`-1 + +1`) |
| 12 | `1010` | `0010` | `0` | `1100` | `0` | `0` | Neg + Pos staying negative (`-6 + +2 = -4`) |
| 13 | `0101` | `1100` | `1` | `0010` | `1` | `0` | 2's-comp subtraction `5 - 3` (`SIM1.cv` ref) |
| 14 | `1111` | `0000` | `1` | `0000` | `1` | `0` | Full 4-stage carry ripple (`15 + 0 + 1`) |
| 15 | `1111` | `1111` | `1` | `1111` | `1` | `0` | Max unsigned + `Cin=1` (`15 + 15 + 1`) |
| 16 | `0101` | `11` $\rightarrow$ `0011` | `0` | `1000` | `0` | `1` | Mismatched width (`4`-bit + `2`-bit) |
| 17 | `1` $\rightarrow$ `0001` | `1111` | `0` | `0000` | `1` | `0` | Mismatched width (`1`-bit + `4`-bit) |
| 18 | `0b0010` $\rightarrow$ `0010` | `0b0101` $\rightarrow$ `0101` | `0` | `0111` | `0` | `0` | `"0b"` prefix + leading zeros |
| 19 | `1000` | `1110` | `1` | `0111` | `1` | `1` | Subtraction overflow (`-8 - 1`) |
| 20 | `1011` | `0100` | `1` | `0000` | `1` | `0` | Subtraction to zero (`-5 - (-5)`) |

### Part B — C++-Only Arbitrary-Width & Input-Rejection Cases
- **Width permutations:**
  - `1`-bit: `"1" + "1"`, `Cin=0` $\rightarrow$ `Sum="0"`, `C1=1`, `V=1`
  - `8`-bit: `"11111111" + "00000001"`, `Cin=0` $\rightarrow$ `Sum="00000000"`, `C8=1`, `V=0`
  - `16`-bit + `4`-bit: `"1000000000000000" + "0001"`, `Cin=0` $\rightarrow$ `Sum="1000000000000001"`, `C16=0`, `V=0`
- **Invalid-input rejection (re-prompted cleanly):**
  - `A` or `B`: `""`, `"102"`, `"abc"`, `"-101"`, `"0b"`, `"1b01"`, `"0bb1"`
  - `Cin`: `"2"`, `"abc"`, `"00"`

---

## Interview Hint Log (`SD-01` Audit Trail)
- **Targeted hints given during interview:**
  1. Strict `Cin` validation (`""`/`"0"` $\rightarrow$ `0`, `"1"` $\rightarrow$ `1`, else reject) rather than treating any non-empty input as `1`.
  2. `std::size_t` vs. `long long` range/signedness clarification and guarding `n >= 1` before `n - 1` downward loop.
  3. Subscript consistency (`C_i` instead of `C_{i-1}` when $C_i$ is carry-in to column $i$).
  4. `std::string(n, '0')` direct index assignment vs. repeated prefix concatenation; `O(n)` space due to dynamic `std::string` buffers.
  5. Prompted `"0b"` prefix edge cases (`"0b"`, `"1b01"`, `"0bb1"`), curriculum constraints list, and concrete 20-case permutations.

---

## 9. Post-Build Verification, Overflow & Archive Links

### Overflow Explanation (`C4` vs. `V` — Learner Verbatim)
> "Sum = 0010 C4 = 1, V = 0, In this particular situation, C4 is not a sign error because C4 shows the output or the extra carry that is produced on the most significant bits addition from both the numbers. Moreover, the whole number we get or the bit set we get after the addition is an unsigned. It does not contain qualities of a signed or unsigned. It is a general one. Now depending upon the data type, whether it is for signed or unsigned, it will be useful. And if the numbers are signed, then the most significant bit of both of them if it is 1 1 only then it can produce 1 0 if there is no carry from the second digit So this tells that even though we are adding both negative numbers as the most significant negative digit. So we get a negative number but only the zero remains out of the one zero so the number becomes positive so we need to show that only when the extra carry and the result of the most significant additions both of them are different like one zero only then will it be assigned error. So for that we are taking C3s or C4 which is stored in V. So V tells the signed error, not C4."

### `Build 1` Reflections / Struggles (Learner Verbatim)
> "there are no struggles for build1, except the 4 debelings and they don't need to be logged in as they were just simply ignorance of me. As while writing code, I initially focus more upon the logic. So I generally forget the test edge cases where weird things happen. So I always require two tries to properly code."

### 20-Case Parity & Edge Verification Summary
- **C++ Implementation:** `block_1/build/binary_adder.cpp` compiled with `g++ -std=c++20 -Wall -Wextra -Wshadow -fsanitize=undefined -g` (`0` warnings).
- **Part A (`20 / 20` Parity Verified):** Automated run comparing `block_1/build/binary_adder.cpp` against the `4-Bit Ripple-Carry Adder` netlist in `block_1/SIM1.cv` (`scope 26007716487`) matched **`20 / 20`** (`Sum`, `C4`, `V`). Learner opted out of re-clicking all 20 cases manually in the CircuitVerse browser UI after verifying the circuit structure and live screenshot (`0101 + 1100 + 1 -> 0010, C4=1, V=0`) in `3.1.6`.
- **Part B (Arbitrary-Width & Edge Inputs):** `1`-bit (`1+1`), `8`-bit (`11111111+00000001`), `16+4`-bit (`1000000000000000+0001`), and invalid/whitespace rejections (`""`, `"   "`, `"0b"`, `"b"`, `"0bb1"`, `"1b01"`, `"102"`, `Cin="2"`, `Cin="abc"`, bare-Enter `Cin`) all passed cleanly (`rc=0`).

### Block 1 Archive Links (`D43`)
- **C++ Binary Adder:** `block_1/build/binary_adder.cpp`
- **CircuitVerse 4-Bit RCA:** `block_1/SIM1.cv` (`projectId: I57DN1YlUM5OXWFzHR2P`; share URL pending learner paste if desired)
- **Wokwi Embedded Blink (`EM-01`):** https://wokwi.com/projects/484870765921809409 · `block_1/EM1.png` · `block_1/EM1_blink.ino`
- **Block 1 Notes (`D43` README replacement):** `block_1/notes/Cpp_Basics_B1.md` · `block_1/notes/Digitial_Num_Sys_B1.md` · `block_1/notes/Design_B1.md`

